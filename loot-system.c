#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NOME 30
#define MAX_TIPO 20
#define PESO_MAX 50.0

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

// Inserir com peso + duplicado
void inserir(Lista *lista) {
    char nome[MAX_NOME], tipo[MAX_TIPO];
    int quantidade, raridade;
    float peso;

    printf("Nome: ");
    fgets(nome, MAX_NOME, stdin);
    nome[strcspn(nome, "\n")] = '\0';

    printf("Tipo: ");
    fgets(tipo, MAX_TIPO, stdin);
    tipo[strcspn(tipo, "\n")] = '\0';

    printf("Quantidade: ");
    scanf("%d", &quantidade);

    printf("Peso por unidade: ");
    scanf("%f", &peso);

    printf("Raridade (1-Comum, 2-Raro, 3-Épico, 4-Lendário): ");
    scanf("%d", &raridade);
    getchar();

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

    Item *novo = malloc(sizeof(Item));

    strcpy(novo->nome, nome);
    strcpy(novo->tipo, tipo);
    novo->quantidade = quantidade;
    novo->peso = peso;
    novo->raridade = raridade;

    novo->proximo = *lista;
    *lista = novo;

    pesoAtual += pesoTotal;

    printf("Item coletado!\n");
}

// Remover item
void remover(Lista *lista) {
    char nome[MAX_NOME];
    printf("Remover item: ");
    fgets(nome, MAX_NOME, stdin);
    nome[strcspn(nome, "\n")] = '\0';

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
    FILE *f = fopen("inventario.txt", "w");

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

// 💾 CARREGAR
void carregar(Lista *lista) {
    FILE *f = fopen("inventario.txt", "r");

    if (!f) return;

    char nome[MAX_NOME], tipo[MAX_TIPO];
    int qtd, rar;
    float peso;

    while (fscanf(f, "%[^;];%[^;];%d;%f;%d\n",
                  nome, tipo, &qtd, &peso, &rar) != EOF) {

        Item *novo = malloc(sizeof(Item));

        strcpy(novo->nome, nome);
        strcpy(novo->tipo, tipo);
        novo->quantidade = qtd;
        novo->peso = peso;
        novo->raridade = rar;

        novo->proximo = *lista;
        *lista = novo;

        pesoAtual += peso * qtd;
    }

    fclose(f);
}

// ================= MAIN =================

int main() {
    Lista inv;
    inicializar(&inv);
    carregar(&inv);

    int op;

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
        printf("\nEscolha uma opção: ");

        scanf("%d", &op);
        getchar();

        switch(op) {
            case 1: inserir(&inv); break;
            case 2: remover(&inv); break;
            case 3: listar(inv); break;
            case 4: salvar(inv); break;
            case 0: salvar(inv); break;
        }

    } while(op != 0);

    return 0;
}