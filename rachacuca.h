#ifndef RACHA_CUCA_H
#define RACHA_CUCA_H

#define MAX_SUP 6
#define MAX_MOV 1000

typedef enum {
    CIMA = 0,
    BAIXO = 1,
    ESQUERDA = 2,
    DIREITA = 3
} Direcao;

typedef struct {
    int N;
    int grade[MAX_SUP][MAX_SUP];
    int linha_vazia;
    int coluna_vazia;

    
    Direcao historico[MAX_MOV];
    int qtd_mov;
} Tabuleiro;

void inicializar_tabuleiro(Tabuleiro *t, int N);
int movimento_valido(const Tabuleiro *t, Direcao dir);
int mover_vazio(Tabuleiro *t, Direcao dir, int registrar_historico);
void embaralhar_tabuleiro(Tabuleiro *t, int passos);
int tabuleiro_resolvido(const Tabuleiro *t);
Direcao direcao_oposta(Direcao dir);
int executar_testes_integridade(const Tabuleiro *t);

#endif