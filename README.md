# Simulador de Escalonamento de CPU

Simula e compara os algoritmos **FCFS**, **SJF** (não preemptivo) e **Round Robin**.

## Estrutura Geral

```
src/          código-fonte (main.cpp, escalonador.h, escalonador.cpp)
testes/       arquivos de entrada e script de testes
docs/         documento do projeto (.docx)
Makefile
```

## Compilar e executar

```bash
make
./escalonador testes/carga_mista.txt 2
```

Uso: `./escalonador <arquivo_de_processos> [quantum]` (quantum padrão = 2).

Formato do arquivo de entrada: uma linha por processo, `NOME CHEGADA DURACAO`.
Linhas que começam com `#` são comentários.

```
P1 0 10
P2 1 2
```

## Testes

```bash
make testes
```

Roda a validação com o exemplo do livro (Silberschatz) e os testes de comparação.
As saídas completas ficam em `testes/resultados/`.

## Alunos

1. Luis Guilherme Lucas Barreto
2. Luiz Guilherme Carvalho Viana
