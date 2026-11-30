#include <stdio.h>
#include <stdlib.h>
#include "rachacuca.h"

void inicializar_tabuleiro(Tabuleiro *t, int N) {
    t->N = N;
    t->qtd_mov = 0;
    int id = 0;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            t->grade[i][j] = id++;
        }
    }

    t->linha_vazia = N - 1;
    t->coluna_vazia = N - 1;
    t->grade[N - 1][N - 1] = -1;
}

Direcao direcao_oposta(Direcao dir) {
    if (dir == CIMA)     return BAIXO;
    if (dir == BAIXO)    return CIMA;
    if (dir == ESQUERDA) return DIREITA;
    return ESQUERDA;
}


int movimento_valido(const Tabuleiro *t, Direcao dir) {
    if (dir == CIMA)     return (t->linha_vazia > 0);
    if (dir == BAIXO)    return (t->linha_vazia < t->N - 1);
    if (dir == ESQUERDA) return (t->coluna_vazia > 0);
    if (dir == DIREITA)  return (t->coluna_vazia < t->N - 1);
    return 0;
}

int mover_vazio(Tabuleiro *t, Direcao dir, int registrar_historico) {
    if (!movimento_valido(t, dir)) {
        return 0;
    }

    int nova_linha = t->linha_vazia;
    int nova_coluna = t->coluna_vazia;

    if (dir == CIMA)     nova_linha--;
    if (dir == BAIXO)    nova_linha++;
    if (dir == ESQUERDA) nova_coluna--;
    if (dir == DIREITA)  nova_coluna++;

    
    t->grade[t->linha_vazia][t->coluna_vazia] = t->grade[nova_linha][nova_coluna];
    t->grade[nova_linha][nova_coluna] = -1;

    t->linha_vazia = nova_linha;
    t->coluna_vazia = nova_coluna;

  
    if (registrar_historico) {
        if (t->qtd_mov > 0 && t->historico[t->qtd_mov - 1] == direcao_oposta(dir)) {
          
            t->qtd_mov--;
        } else if (t->qtd_mov < MAX_MOV) {
            t->historico[t->qtd_mov] = dir;
            t->qtd_mov++;
        }
    }

    return 1;
}

void embaralhar_tabuleiro(Tabuleiro *t, int passos) {
    if (passos > MAX_MOV / 2) passos = MAX_MOV / 2;
    t->qtd_mov = 0;

    while (t->qtd_mov < passos) {
        Direcao sorteada = (Direcao)(rand() % 4);

        if (t->qtd_mov > 0 && sorteada == direcao_oposta(t->historico[t->qtd_mov - 1])) {
            continue;
        }

        mover_vazio(t, sorteada, 1);
    }
}

int tabuleiro_resolvido(const Tabuleiro *t) {
    int id = 0;
    for (int i = 0; i < t->N; i++) {
        for (int j = 0; j < t->N; j++) {
            if (i == t->N - 1 && j == t->N - 1) {
                if (t->grade[i][j] != -1) return 0;
            } else {
                if (t->grade[i][j] != id++) return 0;
            }
        }
    }
    return 1;
}

int executar_testes_integridade(const Tabuleiro *t) {
    int total_celulas = t->N * t->N;
    int contagem[MAX_SUP * MAX_SUP] = {0};
    int vazios = 0;

    for (int i = 0; i < t->N; i++) {
        for (int j = 0; j < t->N; j++) {
            int val = t->grade[i][j];
            if (val == -1) vazios++;
            else if (val >= 0 && val < total_celulas - 1) contagem[val]++;
        }
    }

    if (vazios != 1) return 0;
    for (int k = 0; k < total_celulas - 1; k++) {
        if (contagem[k] != 1) return 0;
    }
    return 1;
}