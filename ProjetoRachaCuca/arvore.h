#ifndef ARVORE_H
#define ARVORE_H

#define MAX_NOS 500000
#define TAM_HASH 100003

typedef struct No {
    int **tabuleiro;
    int n;
    int vazio_lin;
    int vazio_col;
    int g;
    int h;
    int f;
    struct No *pai;
    struct No *filhos[4];
    int num_filhos;
} No;

typedef struct ElementoLista {
    No *no_arvore;
    struct ElementoLista *prox;
} ElementoLista;

typedef struct {
    ElementoLista *inicio;
} FilaPrioridade;

typedef struct {
    ElementoLista *topo;
    int tamanho;
} Pilha;

typedef struct NoHash {
    No *estado;
    struct NoHash *prox;
} NoHash;

// Operações do Nó e Tabuleiro
No* criar_no(int n);
No* clonar_no(No *origem);
int tabuleiros_iguais(No *a, No *b);
void inicializar_resolvido(No *no);
void embaralhar_inicial(No *no);

// Fila de Prioridade
FilaPrioridade* criar_fila_prioridade(void);
void inserir_ordenado(FilaPrioridade *f, No *no);
No* remover_menor(FilaPrioridade *f);
int fila_vazia(FilaPrioridade *f);

// Pilha da Solução
Pilha* criar_pilha(void);
void empilhar(Pilha *p, No *no);
No* desempilhar(Pilha *p);
void limpar_pilha(Pilha **p);

// Tabela Hash (Estados Visitados)
unsigned long calcular_hash(No *no);
int ja_visitado_hash(NoHash **tabela, No *alvo);
void inserir_hash(NoHash **tabela, No *estado);
void liberar_tabela_hash(NoHash **tabela);

#endif