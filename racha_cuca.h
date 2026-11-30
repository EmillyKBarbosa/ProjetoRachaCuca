// Interface//

#ifndef RACHA_CUCA_H
#define RACHA_CUCA_H

#define MAX_SUP 6
#define MAX_MOV 200

typedef enum
{
    CIMA = 0,
    BAIXO = 1,
    ESQUERDA = 2,
    DIREITA = 3
} Direcao;

typedef struct
{
    int N;
    int grade[MAX_SUP][MAX_SUP]; // tipo um mapa na memoria do pc//
    int linha_vazia;
    int coluna_vazia;

    Direcao historico[MAX_MOV];
    int qtd_mov;
} Tabuleiro;

void inicializar_tabuleiro(Tabuleiro *t, int N);

int movimento_valido(const Tabuleiro *t, Direcao dir);

int mover_vazio(Tabuleiro *t, Direcao dir);

void embaralhar_tabuleiro(Tabuleiro *t, int passos);

void imprimir_tabuleiro_texto(const Tabuleiro *t);

void executar_testes_integridade(const Tabuleiro *t);

#endif