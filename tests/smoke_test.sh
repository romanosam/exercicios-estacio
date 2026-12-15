#!/usr/bin/env bash
# Teste de fumaça do Loot System Pro: compila, roda uma sessão simulada
# e confere o que foi salvo em inventario.txt.
set -euo pipefail

RAIZ="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

gcc -Wall -Wextra -std=c11 -o "$TMP/loot_system" "$RAIZ/loot_system.c"
cd "$TMP"

falhar() { echo "FALHOU: $1"; exit 1; }

# Sessão 1: coleta dois itens, tenta estourar o peso, remove um e sai.
SAIDA1="$(printf '%s\n' \
  1 Espada Arma 1 5 3 \
  1 Pocao Consumivel 3 0.5 1 \
  1 Pedra Material 100 1 1 \
  3 \
  2 Pocao \
  0 | ./loot_system)"

echo "$SAIDA1" | grep -q "Item coletado!"       || falhar "não coletou o item"
echo "$SAIDA1" | grep -q "Mochila cheia"        || falhar "não bloqueou o excesso de peso"
echo "$SAIDA1" | grep -q "Item removido!"       || falhar "não removeu o item"
[ "$(cat inventario.txt)" = "Espada;Arma;1;5.00;3" ] || falhar "conteúdo salvo inesperado: $(cat inventario.txt)"

# Sessão 2: reabre o programa e confere se o item foi carregado do arquivo.
SAIDA2="$(printf '%s\n' 3 0 | ./loot_system)"
echo "$SAIDA2" | grep -q "Espada | Arma | Qtd:1" || falhar "não carregou o item salvo"
echo "$SAIDA2" | grep -q "Peso: 5.00 / 50.00"    || falhar "peso carregado incorreto"

# Sessão 3: entrada inválida não pode travar o programa.
SAIDA3="$(printf '%s\n' abc 9 0 | ./loot_system)"
echo "$SAIDA3" | grep -q "Opção inválida." || falhar "não tratou opção inválida"

echo "OK: todos os testes passaram"
