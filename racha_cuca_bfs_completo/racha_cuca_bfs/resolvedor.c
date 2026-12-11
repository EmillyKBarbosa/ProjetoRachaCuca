#include <stdio.h>
#include <stdlib.h>
#include "resolvedor.h"

int eh_objetivo(No *no) {
    int esperado = 1;

    for (int i = 0; i < no->n; i++) {
        for (int j = 0; j < no->n; j++) {
            if (i == no->n - 1 && j == no->n - 1) {
                if (no->tabuleiro[i][j] != 0) return 0;
            } else {
                if (no->tabuleiro[i][j] != esperado) return 0;
                esperado++;
            }
        }
    }

    return 1;
}

Pilha *resolver_racha_cuca(No *estado_atual) {
    No *raiz = clonar_no(estado_atual);
    if (raiz == NULL) return NULL;

    Fila *fila = criar_fila();
    if (fila == NULL) {
        liberar_no(raiz);
        return NULL;
    }

    NoHash **visitados = (NoHash **) calloc(TAM_HASH, sizeof(NoHash *));
    if (visitados == NULL) {
        limpar_fila(fila);
        liberar_no(raiz);
        return NULL;
    }

    enfileirar(fila, raiz);
    inserir_hash(visitados, raiz);

    int quantidade_nos = 1;

    int d_lin[4] = {-1, 1, 0, 0};
    int d_col[4] = {0, 0, -1, 1};

    No *solucao = NULL;

    while (!fila_vazia(fila)) {
        No *atual = desenfileirar(fila);

        
        if (eh_objetivo(atual)) {
            solucao = atual;
            break;
        }

       
        for (int dir = 0; dir < 4; dir++) {
            int nova_lin = atual->vazio_lin + d_lin[dir];
            int nova_col = atual->vazio_col + d_col[dir];

           
            if (nova_lin >= 0 && nova_lin < atual->n &&
                nova_col >= 0 && nova_col < atual->n) {

                if (quantidade_nos >= MAX_NOS) {
                    printf("Limite de estados atingido.\n");
                    break;
                }

                No *filho = clonar_no(atual);
                if (filho == NULL) continue;

              
                filho->tabuleiro[atual->vazio_lin][atual->vazio_col] =
                    filho->tabuleiro[nova_lin][nova_col];

               
                filho->tabuleiro[nova_lin][nova_col] = 0;

                filho->vazio_lin = nova_lin;
                filho->vazio_col = nova_col;
                filho->pai = atual;

                
                if (ja_visitado_hash(visitados, filho)) {
                    liberar_no(filho);
                } else {
                    atual->filhos[atual->num_filhos] = filho;
                    atual->num_filhos++;

                    inserir_hash(visitados, filho);
                    enfileirar(fila, filho);
                    quantidade_nos++;
                }
            }
        }

        if (quantidade_nos >= MAX_NOS) {
            break;
        }
    }

    
    limpar_fila(fila);
    liberar_tabela_hash(visitados);

    if (solucao == NULL) {
        liberar_arvore(raiz);
        return NULL;
    }

   
    Pilha *caminho = criar_pilha();
    if (caminho == NULL) {
        liberar_arvore(raiz);
        return NULL;
    }

    No *cursor = solucao;

    while (cursor != NULL && cursor->pai != NULL) {
        No *copia = clonar_no(cursor);

        if (copia != NULL) {
            empilhar(caminho, copia);
        }

        cursor = cursor->pai;
    }

    
    liberar_arvore(raiz);

    return caminho;
}
