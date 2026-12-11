#ifndef ARVORE_H
#define ARVORE_H

#define MAX_NOS 500000
#define TAM_HASH 100003

typedef struct No {
    int **tabuleiro;
    int n;

    int vazio_lin;
    int vazio_col;

    struct No *pai;
    struct No *filhos[4];
    int num_filhos;
} No;

typedef struct ElementoLista {
    No *no;
    struct ElementoLista *prox;
} ElementoLista;

typedef struct {
    ElementoLista *inicio;
    ElementoLista *fim;
    int tamanho;
} Fila;

typedef struct {
    ElementoLista *topo;
    int tamanho;
} Pilha;

typedef struct NoHash {
    No *estado;
    struct NoHash *prox;
} NoHash;


No *criar_no(int n);
No *clonar_no(No *origem);
void liberar_no(No *no);
void liberar_arvore(No *raiz);
int tabuleiros_iguais(No *a, No *b);
void inicializar_resolvido(No *no);
void embaralhar_inicial(No *no);


Fila *criar_fila(void);
void enfileirar(Fila *fila, No *no);
No *desenfileirar(Fila *fila);
int fila_vazia(Fila *fila);
void limpar_fila(Fila *fila);


Pilha *criar_pilha(void);
void empilhar(Pilha *pilha, No *no);
No *desempilhar(Pilha *pilha);
void limpar_pilha(Pilha **pilha);


unsigned long calcular_hash(No *no);
int ja_visitado_hash(NoHash **tabela, No *alvo);
void inserir_hash(NoHash **tabela, No *estado);
void liberar_tabela_hash(NoHash **tabela);

#endif
