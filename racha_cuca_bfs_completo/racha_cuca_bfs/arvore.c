#include <stdio.h>
#include <stdlib.h>
#include "arvore.h"

No *criar_no(int n) {
    No *novo = (No *) malloc(sizeof(No));
    if (novo == NULL) return NULL;

    novo->n = n;
    novo->vazio_lin = 0;
    novo->vazio_col = 0;
    novo->pai = NULL;
    novo->num_filhos = 0;

    for (int i = 0; i < 4; i++) {
        novo->filhos[i] = NULL;
    }

    novo->tabuleiro = (int **) malloc(n * sizeof(int *));
    if (novo->tabuleiro == NULL) {
        free(novo);
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        novo->tabuleiro[i] = (int *) malloc(n * sizeof(int));
        if (novo->tabuleiro[i] == NULL) {
            for (int j = 0; j < i; j++) free(novo->tabuleiro[j]);
            free(novo->tabuleiro);
            free(novo);
            return NULL;
        }
    }

    return novo;
}

No *clonar_no(No *origem) {
    if (origem == NULL) return NULL;

    No *copia = criar_no(origem->n);
    if (copia == NULL) return NULL;

    copia->vazio_lin = origem->vazio_lin;
    copia->vazio_col = origem->vazio_col;

    for (int i = 0; i < origem->n; i++) {
        for (int j = 0; j < origem->n; j++) {
            copia->tabuleiro[i][j] = origem->tabuleiro[i][j];
        }
    }

    return copia;
}

void liberar_no(No *no) {
    if (no == NULL) return;

    for (int i = 0; i < no->n; i++) {
        free(no->tabuleiro[i]);
    }

    free(no->tabuleiro);
    free(no);
}

void liberar_arvore(No *raiz) {
    if (raiz == NULL) return;

    for (int i = 0; i < raiz->num_filhos; i++) {
        liberar_arvore(raiz->filhos[i]);
    }

    liberar_no(raiz);
}

int tabuleiros_iguais(No *a, No *b) {
    if (a == NULL || b == NULL) return 0;
    if (a->n != b->n) return 0;

    for (int i = 0; i < a->n; i++) {
        for (int j = 0; j < a->n; j++) {
            if (a->tabuleiro[i][j] != b->tabuleiro[i][j]) {
                return 0;
            }
        }
    }

    return 1;
}

void inicializar_resolvido(No *no) {
    int contador = 1;

    for (int i = 0; i < no->n; i++) {
        for (int j = 0; j < no->n; j++) {
            if (i == no->n - 1 && j == no->n - 1) {
                no->tabuleiro[i][j] = 0;
                no->vazio_lin = i;
                no->vazio_col = j;
            } else {
                no->tabuleiro[i][j] = contador;
                contador++;
            }
        }
    }
}

void embaralhar_inicial(No *no) {
    int d_lin[4] = {-1, 1, 0, 0};
    int d_col[4] = {0, 0, -1, 1};
    int direcao_anterior = -1;

    /* Embaralha fazendo movimentos validos a partir do tabuleiro resolvido. */
    int passos = (no->n == 3) ? 30 : 12;

    for (int passo = 0; passo < passos; passo++) {
        int direcao;
        int nova_lin;
        int nova_col;

        while (1) {
            direcao = rand() % 4;

            /* Evita desfazer imediatamente o movimento anterior. */
            if ((direcao == 0 && direcao_anterior == 1) || (direcao == 1 && direcao_anterior == 0) || (direcao == 2 && direcao_anterior == 3) || (direcao == 3 && direcao_anterior == 2)) {
                continue;
            }

            nova_lin = no->vazio_lin + d_lin[direcao];
            nova_col = no->vazio_col + d_col[direcao];

            if (nova_lin >= 0 && nova_lin < no->n &&
                nova_col >= 0 && nova_col < no->n) {
                break;
            }
        }

        no->tabuleiro[no->vazio_lin][no->vazio_col] =
            no->tabuleiro[nova_lin][nova_col];

        no->tabuleiro[nova_lin][nova_col] = 0;

        no->vazio_lin = nova_lin;
        no->vazio_col = nova_col;
        direcao_anterior = direcao;
    }
}



Fila *criar_fila(void) {
    Fila *fila = (Fila *) malloc(sizeof(Fila));
    if (fila == NULL) return NULL;

    fila->inicio = NULL;
    fila->fim = NULL;
    fila->tamanho = 0;

    return fila;
}

void enfileirar(Fila *fila, No *no) {
    ElementoLista *novo = (ElementoLista *) malloc(sizeof(ElementoLista));
    if (novo == NULL) return;

    novo->no = no;
    novo->prox = NULL;

    if (fila->fim == NULL) {
        fila->inicio = novo;
    } else {
        fila->fim->prox = novo;
    }

    fila->fim = novo;
    fila->tamanho++;
}

No *desenfileirar(Fila *fila) {
    if (fila == NULL || fila->inicio == NULL) return NULL;

    ElementoLista *aux = fila->inicio;
    No *no = aux->no;

    fila->inicio = aux->prox;

    if (fila->inicio == NULL) {
        fila->fim = NULL;
    }

    free(aux);
    fila->tamanho--;

    return no;
}

int fila_vazia(Fila *fila) {
    return (fila == NULL || fila->inicio == NULL);
}

void limpar_fila(Fila *fila) {
    if (fila == NULL) return;

    while (!fila_vazia(fila)) {
        desenfileirar(fila);
    }

    free(fila);
}


Pilha *criar_pilha(void) {
    Pilha *pilha = (Pilha *) malloc(sizeof(Pilha));
    if (pilha == NULL) return NULL;

    pilha->topo = NULL;
    pilha->tamanho = 0;

    return pilha;
}

void empilhar(Pilha *pilha, No *no) {
    ElementoLista *novo = (ElementoLista *) malloc(sizeof(ElementoLista));
    if (novo == NULL) return;

    novo->no = no;
    novo->prox = pilha->topo;
    pilha->topo = novo;
    pilha->tamanho++;
}

No *desempilhar(Pilha *pilha) {
    if (pilha == NULL || pilha->topo == NULL) return NULL;

    ElementoLista *aux = pilha->topo;
    No *no = aux->no;

    pilha->topo = aux->prox;
    free(aux);
    pilha->tamanho--;

    return no;
}

void limpar_pilha(Pilha **pilha) {
    if (pilha == NULL || *pilha == NULL) return;

    while ((*pilha)->topo != NULL) {
        liberar_no(desempilhar(*pilha));
    }

    free(*pilha);
    *pilha = NULL;
}

unsigned long calcular_hash(No *no) {
    unsigned long hash = 5381;

    hash = hash * 33 + (unsigned long) no->n;

    for (int i = 0; i < no->n; i++) {
        for (int j = 0; j < no->n; j++) {
            hash = hash * 33 + (unsigned long) no->tabuleiro[i][j];
        }
    }

    return hash;
}

int ja_visitado_hash(NoHash **tabela, No *alvo) {
    unsigned long posicao = calcular_hash(alvo) % TAM_HASH;
    NoHash *atual = tabela[posicao];

    while (atual != NULL) {
        if (tabuleiros_iguais(atual->estado, alvo)) {
            return 1;
        }
        atual = atual->prox;
    }

    return 0;
}

void inserir_hash(NoHash **tabela, No *estado) {
    unsigned long posicao = calcular_hash(estado) % TAM_HASH;

    NoHash *novo = (NoHash *) malloc(sizeof(NoHash));
    if (novo == NULL) return;

    novo->estado = estado;
    novo->prox = tabela[posicao];
    tabela[posicao] = novo;
}

void liberar_tabela_hash(NoHash **tabela) {
    if (tabela == NULL) return;

    for (int i = 0; i < TAM_HASH; i++) {
        NoHash *atual = tabela[i];

        while (atual != NULL) {
            NoHash *aux = atual;
            atual = atual->prox;
            free(aux);
        }
    }

    free(tabela);
}
