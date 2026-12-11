#include <stdio.h>
#include <stdlib.h>
#include "arvore.h"

No* criar_no(int n) {
    No *novo = (No*) malloc(sizeof(No));
    novo->n = n;
    novo->pai = NULL;
    novo->num_filhos = 0;
    novo->g = 0;
    novo->h = 0;
    novo->f = 0;
    for (int i = 0; i < 4; i++) novo->filhos[i] = NULL;

    novo->tabuleiro = (int**) malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        novo->tabuleiro[i] = (int*) malloc(n * sizeof(int));
    }
    return novo;
}

No* clonar_no(No *origem) {
    No *copia = criar_no(origem->n);
    copia->vazio_lin = origem->vazio_lin;
    copia->vazio_col = origem->vazio_col;
    for (int i = 0; i < origem->n; i++) {
        for (int j = 0; j < origem->n; j++) {
            copia->tabuleiro[i][j] = origem->tabuleiro[i][j];
        }
    }
    return copia;
}

int tabuleiros_iguais(No *a, No *b) {
    if (a == NULL || b == NULL) return 0;
    for (int i = 0; i < a->n; i++) {
        for (int j = 0; j < a->n; j++) {
            if (a->tabuleiro[i][j] != b->tabuleiro[i][j]) return 0;
        }
    }
    return 1;
}

void inicializar_resolvido(No *no) {
    int contador = 1;
    int n = no->n;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == n - 1 && j == n - 1) {
                no->tabuleiro[i][j] = 0;
                no->vazio_lin = i;
                no->vazio_col = j;
            } else {
                no->tabuleiro[i][j] = contador++;
            }
        }
    }
}

void embaralhar_inicial(No *no) {
    int d_lin[4] = {-1, 1, 0, 0};
    int d_col[4] = {0, 0, -1, 1};
    int movimento_anterior = -1;
    int total_passos = (no->n <= 3) ? 60 : 30;

    for (int passo = 0; passo < total_passos; passo++) {
        int dir, nova_lin, nova_col;
        while (1) {
            dir = rand() % 4;
            if ((dir == 0 && movimento_anterior == 1) ||
                (dir == 1 && movimento_anterior == 0) ||
                (dir == 2 && movimento_anterior == 3) ||
                (dir == 3 && movimento_anterior == 2)) {
                continue;
            }
            nova_lin = no->vazio_lin + d_lin[dir];
            nova_col = no->vazio_col + d_col[dir];
            if (nova_lin >= 0 && nova_lin < no->n && nova_col >= 0 && nova_col < no->n) {
                break;
            }
        }
        no->tabuleiro[no->vazio_lin][no->vazio_col] = no->tabuleiro[nova_lin][nova_col];
        no->tabuleiro[nova_lin][nova_col] = 0;
        no->vazio_lin = nova_lin;
        no->vazio_col = nova_col;
        movimento_anterior = dir;
    }
}

FilaPrioridade* criar_fila_prioridade(void) {
    FilaPrioridade *f = (FilaPrioridade*) malloc(sizeof(FilaPrioridade));
    f->inicio = NULL;
    return f;
}

void inserir_ordenado(FilaPrioridade *f, No *no) {
    ElementoLista *novo = (ElementoLista*) malloc(sizeof(ElementoLista));
    novo->no_arvore = no;
    novo->prox = NULL;

    if (f->inicio == NULL || no->f < f->inicio->no_arvore->f) {
        novo->prox = f->inicio;
        f->inicio = novo;
    } else {
        ElementoLista *atual = f->inicio;
        while (atual->prox != NULL && atual->prox->no_arvore->f <= no->f) {
            atual = atual->prox;
        }
        novo->prox = atual->prox;
        atual->prox = novo;
    }
}

No* remover_menor(FilaPrioridade *f) {
    if (f->inicio == NULL) return NULL;
    ElementoLista *temp = f->inicio;
    No *no = temp->no_arvore;
    f->inicio = f->inicio->prox;
    free(temp);
    return no;
}

int fila_vazia(FilaPrioridade *f) {
    return (f->inicio == NULL);
}

Pilha* criar_pilha(void) {
    Pilha *p = (Pilha*) malloc(sizeof(Pilha));
    p->topo = NULL;
    p->tamanho = 0;
    return p;
}

void empilhar(Pilha *p, No *no) {
    ElementoLista *novo = (ElementoLista*) malloc(sizeof(ElementoLista));
    novo->no_arvore = no;
    novo->prox = p->topo;
    p->topo = novo;
    p->tamanho++;
}

No* desempilhar(Pilha *p) {
    if (p == NULL || p->topo == NULL) return NULL;
    ElementoLista *temp = p->topo;
    No *no = temp->no_arvore;
    p->topo = temp->prox;
    p->tamanho--;
    free(temp);
    return no;
}

void limpar_pilha(Pilha **p) {
    if (p == NULL || *p == NULL) return;
    while ((*p)->topo != NULL) {
        desempilhar(*p);
    }
    free(*p);
    *p = NULL;
}

unsigned long calcular_hash(No *no) {
    unsigned long hash = 5381;
    for (int i = 0; i < no->n; i++) {
        for (int j = 0; j < no->n; j++) {
            hash = ((hash << 5) + hash) + no->tabuleiro[i][j];
        }
    }
    return hash;
}

int ja_visitado_hash(NoHash **tabela, No *alvo) {
    unsigned long idx = calcular_hash(alvo) % TAM_HASH;
    NoHash *atual = tabela[idx];
    while (atual != NULL) {
        if (tabuleiros_iguais(atual->estado, alvo)) return 1;
        atual = atual->prox;
    }
    return 0;
}

void inserir_hash(NoHash **tabela, No *estado) {
    unsigned long idx = calcular_hash(estado) % TAM_HASH;
    NoHash *novo = (NoHash*) malloc(sizeof(NoHash));
    novo->estado = estado;
    novo->prox = tabela[idx];
    tabela[idx] = novo;
}

void liberar_tabela_hash(NoHash **tabela) {
    for (int i = 0; i < TAM_HASH; i++) {
        NoHash *aux = tabela[i];
        while (aux != NULL) {
            NoHash *tmp = aux;
            aux = aux->prox;
            free(tmp);
        }
    }
    free(tabela);
}