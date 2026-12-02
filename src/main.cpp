// Simulador de escalonamento de CPU: FCFS, SJF e Round Robin
//
// Uso:  ./escalonador <arquivo_de_processos> [quantum]
//   quantum: fatia de tempo do Round Robin (padrao = 2)

#include <cstdlib>
#include <iomanip>
#include <iostream>

#include "escalonador.h"

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Uso: " << argv[0] << " <arquivo_de_processos> [quantum]\n";
        cout << "Exemplo: " << argv[0] << " testes/carga_mista.txt 2\n";
        return 1;
    }

    string arquivo = argv[1];
    int quantum = 2;
    if (argc >= 3) {
        quantum = atoi(argv[2]);
        if (quantum <= 0) {
            cout << "Erro: o quantum deve ser um numero inteiro maior que zero.\n";
            return 1;
        }
    }

    vector<Processo> processos;
    if (!lerProcessos(arquivo, processos)) {
        return 1;
    }

    cout << "Arquivo: " << arquivo << " | Processos: " << processos.size()
         << " | Quantum (RR): " << quantum << "\n";

    // cada algoritmo trabalha em uma copia da lista original
    vector<Processo> pFcfs = processos;
    vector<Trecho> gFcfs = fcfs(pFcfs);
    imprimirResultado("FCFS (First-Come, First-Served)", pFcfs, gFcfs);

    vector<Processo> pSjf = processos;
    vector<Trecho> gSjf = sjf(pSjf);
    imprimirResultado("SJF (Shortest Job First)", pSjf, gSjf);

    vector<Processo> pRr = processos;
    vector<Trecho> gRr = roundRobin(pRr, quantum);
    imprimirResultado("Round Robin (quantum = " + to_string(quantum) + ")", pRr, gRr);

    // tabela final de comparacao
    cout << "\n========== COMPARACAO ==========\n";
    cout << left << setw(14) << "Algoritmo" << setw(16) << "Espera media" << "Retorno medio\n";
    cout << fixed << setprecision(2);
    cout << left << setw(14) << "FCFS" << setw(16) << mediaEspera(pFcfs) << mediaRetorno(pFcfs) << "\n";
    cout << left << setw(14) << "SJF" << setw(16) << mediaEspera(pSjf) << mediaRetorno(pSjf) << "\n";
    cout << left << setw(14) << "RR" << setw(16) << mediaEspera(pRr) << mediaRetorno(pRr) << "\n";

    return 0;
}
