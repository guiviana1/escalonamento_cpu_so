#ifndef ESCALONADOR_H
#define ESCALONADOR_H

#include <string>
#include <vector>

// Dados de um processo da simulacao
struct Processo {
    std::string nome;
    int chegada;   // instante em que o processo chega na fila de prontos
    int duracao;   // tempo total de CPU que o processo precisa (burst)
    int termino;   // instante em que o processo terminou (calculado)
    int retorno;   // termino - chegada (turnaround)
    int espera;    // retorno - duracao (tempo parado na fila)
};

// Um trecho do diagrama; quem usou a CPU e em qual intervalo
struct Trecho {
    std::string nome;  // nome do processo, ou "--" quando a CPU fica ociosa
    int inicio;
    int fim;
};

// Le os processos de um arquivo texto. Retorna false se der erro.
bool lerProcessos(const std::string& arquivo, std::vector<Processo>& processos);

// Algoritmos
std::vector<Trecho> fcfs(std::vector<Processo>& processos);
std::vector<Trecho> sjf(std::vector<Processo>& processos);
std::vector<Trecho> roundRobin(std::vector<Processo>& processos, int quantum);

void imprimirResultado(const std::string& titulo, const std::vector<Processo>& processos, const std::vector<Trecho>& gantt);
double mediaEspera(const std::vector<Processo>& processos);
double mediaRetorno(const std::vector<Processo>& processos);

#endif
