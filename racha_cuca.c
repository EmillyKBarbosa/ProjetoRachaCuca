#include <stdio.h>
#include <stdlib.h>
#include "racha_cuca.h"

void inicializar_tabuleiro(Tabuleiro *t, int N)
{
    t->N = N;
    t->qtd_mov = 0;
    int id = 0;

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            t->grade[i][j] = id++;
        }
    }

    t->linha_vazia = N - 1;
    t->coluna_vazia = N - 1;
    t->grade[N - 1][N - 1] = -1;
}

int movimento_valido(const Tabuleiro *t, Direcao dir)
{
    if (dir == CIMA)
        return (t->linha_vazia > 0);
    if (dir == BAIXO)
        return (t->linha_vazia < t->N - 1);
    if (dir == ESQUERDA)
        return (t->coluna_vazia > 0);
    if (dir == DIREITA)
        return (t->coluna_vazia < t->N - 1);
    return 0;
}
int mover_vazio(Tabuleiro *t, Direcao dir)
{
    if (!movimento_valido(t, dir))
    {
        return 0;
    }

    int nova_linha = t->linha_vazia;
    int nova_coluna = t->coluna_vazia;

    if (dir == CIMA)
        nova_linha--;
    if (dir == BAIXO)
        nova_linha++;
    if (dir == ESQUERDA)
        nova_coluna--;
    if (dir == DIREITA)
    nova_coluna++;

    t->grade[t->linha_vazia][t->coluna_vazia] = t->grade[nova_linha][nova_coluna];
    t->grade[nova_linha][nova_coluna] = -1;

    t->linha_vazia = nova_linha;
    t->coluna_vazia = nova_coluna;

    return 1;
}

static Direcao direcao_oposta(Direcao dir)
{
    if (dir == CIMA)
        return BAIXO;
    if (dir == BAIXO)
        return CIMA;
    if (dir == ESQUERDA)
        return DIREITA;
    return ESQUERDA;
}

void embaralhar_tabuleiro(Tabuleiro *t, int passos)
{
    if (passos > MAX_MOV)
    {
        passos = MAX_MOV;
    }

    t->qtd_mov = 0;

    while (t->qtd_mov < passos)
    {
        Direcao sorteada = (Direcao)(rand() % 4);

        if (t->qtd_mov > 0)
        {
            Direcao anterior = t->historico[t->qtd_mov - 1];
            if (sorteada == direcao_oposta(anterior))
            {
                continue;
            }
        }

        if (mover_vazio(t, sorteada))
        {
            t->historico[t->qtd_mov] = sorteada;
            t->qtd_mov++;
        }
    }
}

void imprimir_tabuleiro_texto(const Tabuleiro *t)
{
    for (int i = 0; i < t->N; i++)
    {
        for (int j = 0; j < t->N; j++)
        {
            if (t->grade[i][j] == -1)
            {
                printf("  [  ] ");
            }
            else
            {
                printf("  %2d   ", t->grade[i][j] + 1);
            }
        }
        printf("\n");
    }
    printf("\n");
}

void executar_testes_integridade(const Tabuleiro *t)
{
    int total_celulas = t->N * t->N;
    int contagem_pecas[MAX_SUP * MAX_SUP] = {0};
    int qtd_vazios = 0;

    for (int i = 0; i < t->N; i++)
    {
        for (int j = 0; j < t->N; j++)
        {
            int val = t->grade[i][j];
            if (val == -1)
            {
                qtd_vazios++;
            }
            else if (val >= 0 && val < total_celulas - 1)
            {
                contagem_pecas[val]++;
            }
        }
    }

    int ok = (qtd_vazios == 1);
    for (int k = 0; k < total_celulas - 1; k++)
    {
        if (contagem_pecas[k] != 1)
        {
            ok = 0;
        }
    }

    if (ok)
    {
        printf("[TESTE OK] Todas as %d pecas estao presentes exatamente uma vez e ha apenas 1 vazio.\n", total_celulas - 1);
    }
    else
    {
        printf("[ERRO DE INTEGRIDADE] Falha na contagem das pecas!\n");
    }
}