#!/bin/bash
# Executa os testes do simulador e salva as saidas em testes/resultados/
# Uso (na raiz do projeto):  make testes   ou   bash testes/executar_testes.sh

cd "$(dirname "$0")/.." || exit 1
PROG=./escalonador
OUT=testes/resultados
mkdir -p "$OUT"

if [ ! -x "$PROG" ]; then
    echo "Compile antes com: make"
    exit 1
fi

# ---------------------------------------------------------------
# Teste 0 - Validacao: exemplo do livro com resultado conhecido
# ---------------------------------------------------------------
echo "== Teste 0: validacao com o exemplo do livro (quantum 4) =="
$PROG testes/validacao_livro.txt 4 > "$OUT/teste0_validacao.txt"

falhas=0
verificar() {  # verificar <algoritmo> <espera_esperada>
    obtido=$(grep "^$1 " "$OUT/teste0_validacao.txt" | tail -1 | awk '{print $2}')
    if [ "$obtido" == "$2" ]; then
        echo "  [OK]     $1: espera media = $obtido"
    else
        echo "  [FALHOU] $1: esperado $2, obtido $obtido"
        falhas=$((falhas + 1))
    fi
}
verificar FCFS 17.00
verificar SJF 3.00
verificar RR 5.67

# ---------------------------------------------------------------
# Teste 1 - Carga mista (processo longo chega primeiro), quantum 2
# ---------------------------------------------------------------
echo
echo "== Teste 1: carga mista, quantum 2 =="
$PROG testes/carga_mista.txt 2 > "$OUT/teste1_carga_mista.txt"
sed -n '/COMPARACAO/,$p' "$OUT/teste1_carga_mista.txt"

# ---------------------------------------------------------------
# Teste 2 - Carga uniforme (todos iguais), quantum 2
# ---------------------------------------------------------------
echo
echo "== Teste 2: carga uniforme, quantum 2 =="
$PROG testes/carga_uniforme.txt 2 > "$OUT/teste2_carga_uniforme.txt"
sed -n '/COMPARACAO/,$p' "$OUT/teste2_carga_uniforme.txt"

# ---------------------------------------------------------------
# Teste 3 - Influencia do quantum no Round Robin (carga mista)
# ---------------------------------------------------------------
echo
echo "== Teste 3: Round Robin na carga mista com quantum 1, 2, 4 e 10 =="
printf "%-9s%-14s%s\n" "Quantum" "Espera media" "Retorno medio"
for q in 1 2 4 10; do
    $PROG testes/carga_mista.txt $q > "$OUT/teste3_quantum_$q.txt"
    linha=$(grep "^RR " "$OUT/teste3_quantum_$q.txt")
    printf "%-9s%-14s%s\n" "$q" $(echo $linha | awk '{print $2, $3}')
done

echo
echo "Saidas completas em $OUT/"
if [ $falhas -gt 0 ]; then
    echo "Validacao: $falhas falha(s)."
    exit 1
fi
echo "Validacao: todos os resultados conferem com o livro."
