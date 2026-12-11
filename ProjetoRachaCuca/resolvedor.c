#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "resolvedor.h"

int calcular_manhattan(No *no) {
    int dist = 0;
    int n = no->n;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int val = no->tabuleiro[i][j];
            if (val != 0) {
                int alvo_lin = (val - 1) / n;
                int alvo_col = (val - 1) % n;
                dist += abs(i - alvo_lin) + abs(j - alvo_col);
            }
        }
    }
    return dist;
}

int eh_objetivo(No *no) {
    return (no->h == 0);
}

Pilha* resolver_racha_cuca(No *estado_atual) {
    No *raiz = clonar_no(estado_atual);
    raiz->pai = NULL;
    raiz->g = 0;
    raiz->h = calcular_manhattan(raiz);
    raiz->f = raiz->g + raiz->h;

    if (eh_objetivo(raiz)) {
        return criar_pilha();
    }

    FilaPrioridade *abertos = criar_fila_prioridade();
    inserir_ordenado(abertos, raiz);

    NoHash **tabela_fechados = (NoHash**) calloc(TAM_HASH, sizeof(NoHash*));
    long qtd_explorados = 0;

    int d_lin[4] = {-1, 1, 0, 0};
    int d_col[4] = {0, 0, -1, 1};

    No *no_solucao = NULL;

    while (!fila_vazia(abertos)) {
        No *atual = remover_menor(abertos);

        if (eh_objetivo(atual)) {
            no_solucao = atual;
            break;
        }

        if (ja_visitado_hash(tabela_fechados, atual)) {
            continue;
        }

        if (qtd_explorados >= MAX_NOS) {
            printf("Limite maximo de %d estados atingido!\n", MAX_NOS);
            break;
        }

        inserir_hash(tabela_fechados, atual);
        qtd_explorados++;

        for (int dir = 0; dir < 4; dir++) {
            int nova_lin = atual->vazio_lin + d_lin[dir];
            int nova_col = atual->vazio_col + d_col[dir];

            if (nova_lin >= 0 && nova_lin < atual->n && nova_col >= 0 && nova_col < atual->n) {
                No *filho = clonar_no(atual);
                filho->tabuleiro[atual->vazio_lin][atual->vazio_col] = filho->tabuleiro[nova_lin][nova_col];
                filho->tabuleiro[nova_lin][nova_col] = 0;
                filho->vazio_lin = nova_lin;
                filho->vazio_col = nova_col;

                if (ja_visitado_hash(tabela_fechados, filho)) {
                    for (int i = 0; i < filho->n; i++) free(filho->tabuleiro[i]);
                    free(filho->tabuleiro);
                    free(filho);
                    continue;
                }

                filho->pai = atual;
                filho->g = atual->g + 1;
                filho->h = calcular_manhattan(filho);
                filho->f = filho->g + (filho->h * 2);

                atual->filhos[atual->num_filhos++] = filho;
                inserir_ordenado(abertos, filho);
            }
        }
    }

    liberar_tabela_hash(tabela_fechados);

    if (no_solucao == NULL) {
        while (!fila_vazia(abertos)) remover_menor(abertos);
        free(abertos);
        return NULL;
    }

    Pilha *caminho = criar_pilha();
    No *cursor = no_solucao;
    while (cursor != NULL && cursor->pai != NULL) {
        empilhar(caminho, cursor);
        cursor = cursor->pai;
    }

    while (!fila_vazia(abertos)) remover_menor(abertos);
    free(abertos);

    return caminho;
}