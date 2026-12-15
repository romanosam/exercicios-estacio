# Loot System Pro

Simulador de gerenciamento de inventário inspirado em RPGs clássicos, escrito em C. Os itens ficam em uma **lista encadeada simples**, com limite de peso da mochila, raridade colorida no terminal e persistência em arquivo.

![Linguagem](https://img.shields.io/badge/linguagem-C-00599C)
![CI](https://github.com/romanosam/exercicios-estacio/actions/workflows/ci.yml/badge.svg)
![Licença](https://img.shields.io/badge/licen%C3%A7a-MIT-green)

## Funcionalidades

- **Inventário dinâmico:** coleta e remoção de itens em tempo real, com alocação de memória por item (`malloc`/`free`).
- **Limite de peso:** a mochila suporta no máximo `50.0` unidades; itens que estourariam esse limite são recusados.
- **Itens repetidos:** coletar um item com o mesmo nome apenas soma a quantidade.
- **Raridade:** Comum (verde), Raro (azul), Épico (roxo) e Lendário (amarelo), exibidas com cores ANSI.
- **Persistência:** o inventário é carregado de `inventario.txt` ao abrir e salvo ao sair ou pela opção 4.
- **Entrada validada:** valores inválidos (letras, números negativos, raridade fora de 1 a 4, nome vazio) são recusados sem travar o programa.

## Como compilar e executar

Precisa de um compilador C (`gcc`). No Windows, use MinGW ou o WSL.

```bash
gcc -Wall -Wextra -std=c11 -o loot_system loot_system.c
./loot_system          # no Windows: loot_system.exe
```

O arquivo `inventario.txt` é criado na pasta em que o programa for executado.

## Exemplo de uso

Depois de coletar três itens e escolher a opção `3 - Ver Inventário`:

```text
========= INVENTÁRIO =========
Peso: 11.50 / 50.00
[1] Pocao | Consumivel | Qtd:3 | Peso:0.50
[2] Escudo | Armadura | Qtd:2 | Peso:2.50
[3] Espada | Arma | Qtd:1 | Peso:5.00
==============================
```

Formato do arquivo salvo (`nome;tipo;quantidade;peso;raridade`):

```text
Pocao;Consumivel;3;0.50;1
Escudo;Armadura;2;2.50;4
Espada;Arma;1;5.00;3
```

## Como o código está organizado

| Elemento | Função |
| --- | --- |
| `struct Item` | nó da lista: nome, tipo, quantidade, peso, raridade e ponteiro para o próximo |
| `inserir` / `remover` | coletam e removem itens, atualizando o peso atual |
| `buscar` | procura um item pelo nome percorrendo a lista |
| `listar` | mostra o inventário com a cor de cada raridade |
| `salvar` / `carregar` | gravam e leem `inventario.txt`; linhas inválidas do arquivo são ignoradas |
| `liberar` | libera toda a lista antes de encerrar |

## Testes

O teste de fumaça compila o programa, simula uma sessão completa (coletar, estourar o peso, remover, salvar, reabrir) e confere o arquivo gerado:

```bash
bash tests/smoke_test.sh
```

O mesmo teste roda automaticamente no GitHub Actions a cada push.

## Conceitos praticados

Ponteiros e ponteiros para ponteiros, alocação dinâmica, listas encadeadas, leitura e escrita de arquivos texto, validação de entrada e liberação de memória.

## Licença

Distribuído sob a licença MIT. Veja o arquivo [LICENSE](LICENSE).
