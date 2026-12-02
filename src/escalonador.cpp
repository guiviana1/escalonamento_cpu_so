#include "escalonador.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <queue>
#include <sstream>

using namespace std;

// ---------------------------------------------------------------
// Leitura do arquivo de entrada
// Formato de cada linha: NOME CHEGADA DURACAO   (ex.: P1 0 5)
// Linhas vazias ou comecando com # sao ignoradas.
// ---------------------------------------------------------------
bool lerProcessos(const string& arquivo, vector<Processo>& processos) {
    ifstream entrada(arquivo);
    if (!entrada.is_open()) {
        cout << "Erro: nao foi possivel abrir o arquivo " << arquivo << endl;
        return false;
    }

    string linha;
    while (getline(entrada, linha)) {
        if (linha.empty() || linha[0] == '#') {
            continue;
        }
        stringstream ss(linha);
        Processo p;
        if (!(ss >> p.nome >> p.chegada >> p.duracao) || p.chegada < 0 || p.duracao <= 0) {
            cout << "Erro: linha invalida: " << linha << endl;
            return false;
        }
        p.termino = 0;
        p.retorno = 0;
        p.espera = 0;
        processos.push_back(p);
    }

    if (processos.empty()) {
        cout << "Erro: nenhum processo encontrado no arquivo." << endl;
        return false;
    }
    return true;
}

// Calcula retorno e espera de um processo que acabou de terminar
static void finalizar(Processo& p, int tempo) {
    p.termino = tempo;
    p.retorno = p.termino - p.chegada;
    p.espera = p.retorno - p.duracao;
}

// Adiciona um trecho ao Gantt (junta com o anterior se for o mesmo processo)
static void adicionarTrecho(vector<Trecho>& gantt, const string& nome, int inicio, int fim) {
    if (!gantt.empty() && gantt.back().nome == nome && gantt.back().fim == inicio) {
        gantt.back().fim = fim;
    } else {
        Trecho t;
        t.nome = nome;
        t.inicio = inicio;
        t.fim = fim;
        gantt.push_back(t);
    }
}

// ---------------------------------------------------------------
// FCFS - First-Come, First-Served (nao preemptivo)
// Executa os processos na ordem de chegada.
// ---------------------------------------------------------------
vector<Trecho> fcfs(vector<Processo>& processos) {
    vector<Trecho> gantt;
    int n = processos.size();
    vector<bool> feito(n, false);
    int tempo = 0;

    for (int k = 0; k < n; k++) {
        // escolhe o processo que chegou primeiro entre os que faltam
        int escolhido = -1;
        for (int i = 0; i < n; i++) {
            if (!feito[i] && (escolhido == -1 || processos[i].chegada < processos[escolhido].chegada)) {
                escolhido = i;
            }
        }

        // se a CPU ficar livre antes da chegada, ela fica ociosa
        if (tempo < processos[escolhido].chegada) {
            adicionarTrecho(gantt, "--", tempo, processos[escolhido].chegada);
            tempo = processos[escolhido].chegada;
        }

        adicionarTrecho(gantt, processos[escolhido].nome, tempo, tempo + processos[escolhido].duracao);
        tempo += processos[escolhido].duracao;
        finalizar(processos[escolhido], tempo);
        feito[escolhido] = true;
    }
    return gantt;
}

// ---------------------------------------------------------------
// SJF - Shortest Job First (nao preemptivo)
// Entre os processos que ja chegaram, executa o de menor duracao.
// ---------------------------------------------------------------
vector<Trecho> sjf(vector<Processo>& processos) {
    vector<Trecho> gantt;
    int n = processos.size();
    vector<bool> feito(n, false);
    int tempo = 0;
    int concluidos = 0;

    while (concluidos < n) {
        int escolhido = -1;
        for (int i = 0; i < n; i++) {
            if (feito[i] || processos[i].chegada > tempo) {
                continue;
            }
            if (escolhido == -1 || processos[i].duracao < processos[escolhido].duracao) {
                escolhido = i;
            }
        }

        if (escolhido == -1) {
            // nenhum processo pronto: avanca ate a proxima chegada
            int proxima = -1;
            for (int i = 0; i < n; i++) {
                if (!feito[i] && (proxima == -1 || processos[i].chegada < proxima)) {
                    proxima = processos[i].chegada;
                }
            }
            adicionarTrecho(gantt, "--", tempo, proxima);
            tempo = proxima;
            continue;
        }

        adicionarTrecho(gantt, processos[escolhido].nome, tempo, tempo + processos[escolhido].duracao);
        tempo += processos[escolhido].duracao;
        finalizar(processos[escolhido], tempo);
        feito[escolhido] = true;
        concluidos++;
    }
    return gantt;
}

// Coloca na fila (em ordem de chegada) os processos que ja chegaram
// ate o instante 'tempo' e que ainda nao entraram na fila
static void adicionarChegadas(const vector<Processo>& processos, vector<bool>& naFila,
                              queue<int>& fila, int tempo) {
    int n = processos.size();
    while (true) {
        int primeiro = -1;
        for (int i = 0; i < n; i++) {
            if (!naFila[i] && processos[i].chegada <= tempo &&
                (primeiro == -1 || processos[i].chegada < processos[primeiro].chegada)) {
                primeiro = i;
            }
        }
        if (primeiro == -1) {
            break;
        }
        fila.push(primeiro);
        naFila[primeiro] = true;
    }
}

// ---------------------------------------------------------------
// Round Robin (preemptivo)
// Cada processo usa a CPU por no maximo 'quantum' unidades de tempo
// e, se nao terminou, volta para o fim da fila de prontos.
// ---------------------------------------------------------------
vector<Trecho> roundRobin(vector<Processo>& processos, int quantum) {
    vector<Trecho> gantt;
    int n = processos.size();
    vector<int> restante(n);
    vector<bool> naFila(n, false);  // ja entrou na fila alguma vez
    for (int i = 0; i < n; i++) {
        restante[i] = processos[i].duracao;
    }

    queue<int> fila;
    int tempo = 0;
    int concluidos = 0;

    while (concluidos < n) {
        // coloca na fila os processos que chegaram ate o tempo atual
        adicionarChegadas(processos, naFila, fila, tempo);

        if (fila.empty()) {
            // CPU ociosa ate o proximo processo chegar
            int proxima = -1;
            for (int i = 0; i < n; i++) {
                if (!naFila[i] && (proxima == -1 || processos[i].chegada < proxima)) {
                    proxima = processos[i].chegada;
                }
            }
            adicionarTrecho(gantt, "--", tempo, proxima);
            tempo = proxima;
            continue;
        }

        int atual = fila.front();
        fila.pop();

        int fatia = quantum;
        if (restante[atual] < fatia) {
            fatia = restante[atual];
        }
        adicionarTrecho(gantt, processos[atual].nome, tempo, tempo + fatia);
        tempo += fatia;
        restante[atual] -= fatia;

        // processos que chegaram durante essa fatia entram na fila
        // antes do processo que foi interrompido
        adicionarChegadas(processos, naFila, fila, tempo);

        if (restante[atual] > 0) {
            fila.push(atual);  // volta para o fim da fila
        } else {
            finalizar(processos[atual], tempo);
            concluidos++;
        }
    }
    return gantt;
}

// ---------------------------------------------------------------
// Exibicao dos resultados
// ---------------------------------------------------------------
double mediaEspera(const vector<Processo>& processos) {
    double soma = 0;
    for (int i = 0; i < (int)processos.size(); i++) {
        soma += processos[i].espera;
    }
    return soma / processos.size();
}

double mediaRetorno(const vector<Processo>& processos) {
    double soma = 0;
    for (int i = 0; i < (int)processos.size(); i++) {
        soma += processos[i].retorno;
    }
    return soma / processos.size();
}

void imprimirResultado(const string& titulo, const vector<Processo>& processos,
                       const vector<Trecho>& gantt) {
    cout << "\n========== " << titulo << " ==========\n";

    cout << "Diagrama de Gantt:\n";
    for (int i = 0; i < (int)gantt.size(); i++) {
        cout << "[" << gantt[i].inicio << "-" << gantt[i].fim << "] " << gantt[i].nome << "  ";
    }
    cout << "\n\n";

    cout << left << setw(10) << "Processo" << setw(9) << "Chegada" << setw(9) << "Duracao"
         << setw(9) << "Termino" << setw(9) << "Retorno" << setw(9) << "Espera" << "\n";
    for (int i = 0; i < (int)processos.size(); i++) {
        const Processo& p = processos[i];
        cout << left << setw(10) << p.nome << setw(9) << p.chegada << setw(9) << p.duracao
             << setw(9) << p.termino << setw(9) << p.retorno << setw(9) << p.espera << "\n";
    }

    cout << fixed << setprecision(2);
    cout << "Tempo medio de espera:  " << mediaEspera(processos) << "\n";
    cout << "Tempo medio de retorno: " << mediaRetorno(processos) << "\n";
}
