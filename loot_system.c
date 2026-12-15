/*
 * Loot System Pro
 * Simulador de inventário inspirado em RPGs clássicos.
 * Os itens ficam em uma lista encadeada simples, com limite de peso e
 * persistência em arquivo texto (inventario.txt).
 *
 * Compilar:  gcc -Wall -Wextra -std=c11 -o loot_system loot_system.c
 * Executar:  ./loot_system
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define MAX_NOME 30
#define MAX_TIPO 20
#define PESO_MAX 50.0
#define ARQUIVO "inventario.txt"

// CORES ANSI
#define RESET "\033[0m"
#define VERDE "\033[32m"
#define AZUL "\033[34m"
#define ROXO "\033[35m"
#define AMARELO "\033[33m"

// ================= STRUCT =================
typedef struct Item {
    char nome[MAX_NOME];
    char tipo[MAX_TIPO];
    int quantidade;
    float peso;
    int raridade; // 1 comum, 2 raro, 3 épico, 4 lendário
    struct Item *proximo;
} Item;

typedef Item* Lista;

float pesoAtual = 0;

// ================= UTIL =================
const char* corRaridade(int r) {
    switch(r) {
        case 1: return VERDE;   // comum
        case 2: return AZUL;    // raro
        case 3: return ROXO;    // épico
        case 4: return AMARELO; // lendário
        default: return RESET;
    }
}

// No Windows, liga o suporte a cores ANSI e a saída em UTF-8 no terminal.
static void prepararTerminal(void) {
#ifdef _WIN32
    HANDLE saida = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modo = 0;
    SetConsoleOutputCP(65001);
    if (saida != INVALID_HANDLE_VALUE && GetConsoleMode(saida, &modo)) {
        SetConsoleMode(saida, modo | 0x0004); // ENABLE_VIRTUAL_TERMINAL_PROCESSING
    }
#endif
}

// Lê uma linha de texto sem estourar o buffer; descarta o que passar do limite.
static void lerTexto(char *destino, size_t tamanho) {
    if (!fgets(destino, (int)tamanho, stdin)) {
        destino[0] = '\0';
        return;
    }
    size_t len = strcspn(destino, "\n");
    if (destino[len] == '\n') {
        destino[len] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
}

// Retorna 1 se leu um número, 0 se a entrada era inválida e -1 se acabou a entrada.
static int lerInteiro(const char *mensagem, int *valor) {
    char linha[64];
    printf("%s", mensagem);
    if (!fgets(linha, sizeof linha, stdin)) return -1;
    return sscanf(linha, "%d", valor) == 1;
}

static int lerDecimal(const char *mensagem, float *valor) {
    char linha[64];
    printf("%s", mensagem);
    if (!fgets(linha, sizeof linha, stdin)) return -1;
    return sscanf(linha, "%f", valor) == 1;
}

// ================= FUNÇÕES =================

void inicializar(Lista *lista) {
    *lista = NULL;
}

Item* buscar(Lista lista, const char *nome) {
    while (lista) {
        if (strcmp(lista->nome, nome) == 0)
            return lista;
        lista = lista->proximo;
    }
    return NULL;
}

static Item* criarItem(const char *nome, const char *tipo, int quantidade, float peso, int raridade) {
    Item *novo = malloc(sizeof(Item));
    if (!novo) return NULL;

    strcpy(novo->nome, nome);
    strcpy(novo->tipo, tipo);
    novo->quantidade = quantidade;
    novo->peso = peso;
    novo->raridade = raridade;
    novo->proximo = NULL;
    return novo;
}

// Inserir com peso + duplicado
void inserir(Lista *lista) {
    char nome[MAX_NOME], tipo[MAX_TIPO];
    int quantidade, raridade;
    float peso;

    printf("Nome: ");
    lerTexto(nome, sizeof nome);
    if (nome[0] == '\0' || strchr(nome, ';')) {
        printf("Nome inválido (não pode ser vazio nem conter ';').\n");
        return;
    }

    printf("Tipo: ");
    lerTexto(tipo, sizeof tipo);
    if (tipo[0] == '\0' || strchr(tipo, ';')) {
        printf("Tipo inválido (não pode ser vazio nem conter ';').\n");
        return;
    }

    if (lerInteiro("Quantidade: ", &quantidade) != 1 || quantidade <= 0) {
        printf("Quantidade inválida.\n");
        return;
    }

    if (lerDecimal("Peso por unidade: ", &peso) != 1 || peso < 0) {
        printf("Peso inválido.\n");
        return;
    }

    if (lerInteiro("Raridade (1-Comum, 2-Raro, 3-Épico, 4-Lendário): ", &raridade) != 1
            || raridade < 1 || raridade > 4) {
        printf("Raridade inválida.\n");
        return;
    }

    float pesoTotal = peso * quantidade;

    // 🔒 Limite de peso
    if (pesoAtual + pesoTotal > PESO_MAX) {
        printf("⚠ Mochila cheia! Peso excedido.\n");
        return;
    }

    // 🔥 Atualizar duplicado
    Item *existe = buscar(*lista, nome);
    if (existe) {
        existe->quantidade += quantidade;
        pesoAtual += pesoTotal;
        printf("Quantidade atualizada!\n");
        return;
    }

    Item *novo = criarItem(nome, tipo, quantidade, peso, raridade);
    if (!novo) {
        printf("Sem memória para criar o item.\n");
        return;
    }

    novo->proximo = *lista;
    *lista = novo;

    pesoAtual += pesoTotal;

    printf("Item coletado!\n");
}

// Remover item
void remover(Lista *lista) {
    char nome[MAX_NOME];
    printf("Remover item: ");
    lerTexto(nome, sizeof nome);

    Item *atual = *lista, *ant = NULL;

    while (atual) {
        if (strcmp(atual->nome, nome) == 0) {

            pesoAtual -= atual->peso * atual->quantidade;

            if (!ant)
                *lista = atual->proximo;
            else
                ant->proximo = atual->proximo;

            free(atual);
            printf("Item removido!\n");
            return;
        }
        ant = atual;
        atual = atual->proximo;
    }

    printf("Item não encontrado.\n");
}

// Listar estilo HUD
void listar(Lista lista) {
    printf("\n========= INVENTÁRIO =========\n");
    printf("Peso: %.2f / %.2f\n", pesoAtual, PESO_MAX);

    if (!lista) {
        printf("Mochila vazia\n");
        return;
    }

    int i = 1;
    while (lista) {
        printf("%s[%d] %s | %s | Qtd:%d | Peso:%.2f%s\n",
               corRaridade(lista->raridade),
               i++,
               lista->nome,
               lista->tipo,
               lista->quantidade,
               lista->peso,
               RESET);

        lista = lista->proximo;
    }

    printf("==============================\n");
}

// 💾 SALVAR
void salvar(Lista lista) {
    FILE *f = fopen(ARQUIVO, "w");

    if (!f) {
        printf("Não foi possível salvar o inventário em %s.\n", ARQUIVO);
        return;
    }

    while (lista) {
        fprintf(f, "%s;%s;%d;%.2f;%d\n",
                lista->nome,
                lista->tipo,
                lista->quantidade,
                lista->peso,
                lista->raridade);

        lista = lista->proximo;
    }

    fclose(f);
    printf("Inventário salvo!\n");
}

// 💾 CARREGAR (mantém a ordem do arquivo; ignora linhas inválidas)
void carregar(Lista *lista) {
    FILE *f = fopen(ARQUIVO, "r");

    if (!f) return;

    char linha[128];
    char nome[MAX_NOME], tipo[MAX_TIPO];
    int qtd, rar;
    float peso;
    Item *ultimo = NULL;

    while (fgets(linha, sizeof linha, f)) {
        if (sscanf(linha, "%29[^;];%19[^;];%d;%f;%d", nome, tipo, &qtd, &peso, &rar) != 5)
            continue;
        if (qtd <= 0 || peso < 0 || rar < 1 || rar > 4)
            continue;

        Item *novo = criarItem(nome, tipo, qtd, peso, rar);
        if (!novo) break;

        if (ultimo)
            ultimo->proximo = novo;
        else
            *lista = novo;
        ultimo = novo;

        pesoAtual += peso * qtd;
    }

    fclose(f);
}

// Libera toda a lista antes de encerrar.
void liberar(Lista lista) {
    while (lista) {
        Item *proximo = lista->proximo;
        free(lista);
        lista = proximo;
    }
}

// ================= MAIN =================

int main(void) {
    Lista inv;
    inicializar(&inv);
    prepararTerminal();
    carregar(&inv);

    int op = -1;

    do {
        printf("\n==== LOOT SYSTEM PRO ====\n");
        printf("Sistema de gerenciamento de inventário com limite de peso de %.1f unidades.\n", PESO_MAX);
        printf("Peso atual: %.2f / %.1f\n", pesoAtual, PESO_MAX);
        printf("\nOpções disponíveis:\n");
        printf("1 - Coletar Item: Adicione um novo item ao inventário, especificando nome, tipo, quantidade, peso por unidade e raridade (1-Comum, 2-Raro, 3-Épico, 4-Lendário).\n");
        printf("2 - Remover Item: Remova um item do inventário pelo nome, liberando o espaço ocupado.\n");
        printf("3 - Ver Inventário: Exiba todos os itens coletados, com suas quantidades, pesos e raridades coloridas.\n");
        printf("4 - Salvar Inventário: Salve o estado atual do inventário em um arquivo para persistência.\n");
        printf("0 - Sair: Encerre o programa (o inventário será salvo automaticamente).\n");

        int leitura = lerInteiro("\nEscolha uma opção: ", &op);
        if (leitura == -1) {
            op = 0; // fim da entrada: salva e sai
        } else if (leitura == 0) {
            printf("Opção inválida.\n");
            op = -1;
            continue;
        }

        switch(op) {
            case 1: inserir(&inv); break;
            case 2: remover(&inv); break;
            case 3: listar(inv); break;
            case 4: salvar(inv); break;
            case 0: salvar(inv); break;
            default: printf("Opção inválida.\n");
        }

    } while(op != 0);

    liberar(inv);
    return 0;
}
