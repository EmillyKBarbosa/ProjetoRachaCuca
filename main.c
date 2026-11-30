#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "racha_cuca.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

void salvar_imagem_tabuleiro(const Tabuleiro *t, unsigned char *img_orig, 
                             int larg_orig, int larg_peca, int alt_peca, 
                             const char *nome_arquivo) {
    int N = t->N;
    int larg_util = larg_peca * N;
    int alt_util = alt_peca * N;
    int total_bytes = larg_util * alt_util * 3;

    unsigned char *buffer = (unsigned char *)malloc(total_bytes);
    if (!buffer) return;

    for (int i = 0; i < total_bytes; i++) {
        buffer[i] = 255;
    }

    for (int lin_dest = 0; lin_dest < N; lin_dest++) {
        for (int col_dest = 0; col_dest < N; col_dest++) {
            int id_peca = t->grade[lin_dest][col_dest];
            if (id_peca == -1) continue;

            int lin_orig = id_peca / N;
            int col_orig = id_peca % N;

            for (int y = 0; y < alt_peca; y++) {
                for (int x = 0; x < larg_peca; x++) {
                    int orig_x = col_orig * larg_peca + x;
                    int orig_y = lin_orig * alt_peca + y;

                    int dest_x = col_dest * larg_peca + x;
                    int dest_y = lin_dest * alt_peca + y;

                    int idx_orig = (orig_y * larg_orig + orig_x) * 3;
                    int idx_dest = (dest_y * larg_util + dest_x) * 3;

                    buffer[idx_dest]     = img_orig[idx_orig];
                    buffer[idx_dest + 1] = img_orig[idx_orig + 1];
                    buffer[idx_dest + 2] = img_orig[idx_orig + 2];
                }
            }
        }
    }

    stbi_write_png(nome_arquivo, larg_util, alt_util, 3, buffer, larg_util * 3);
    free(buffer);
}

Direcao inverter_direcao(Direcao d) {
    if (d == CIMA)     return BAIXO;
    if (d == BAIXO)    return CIMA;
    if (d == ESQUERDA) return DIREITA;
    return ESQUERDA;
}

const char* nome_direcao(Direcao d) {
    if (d == CIMA)     return "CIMA";
    if (d == BAIXO)    return "BAIXO";
    if (d == ESQUERDA) return "ESQUERDA";
    return "DIREITA";
}

int main() {
    srand((unsigned int)time(NULL));

    char caminho[256];
    int N, passos_embaralhar;

    printf("=== PROJETO RACHA CUCA (SIN 216 - UFV) ===\n");
    printf("Digite o nome da imagem (ex: lena.png): ");
    scanf("%255s", caminho);

    printf("Digite o tamanho N do tabuleiro (2 a 6): ");
    scanf("%d", &N);

    if (N < 2 || N > MAX_SUP) {
        printf("Erro: Tamanho N invalido! Deve ser entre 2 e %d.\n", MAX_SUP);
        return 1;
    }

    int larg_orig, alt_orig, canais;
    unsigned char *img_orig = stbi_load(caminho, &larg_orig, &alt_orig, &canais, 3);
    if (img_orig == NULL) {
        printf("Erro: Nao foi possivel abrir a imagem '%s'.\n", caminho);
        return 1;
    }

    int larg_peca = larg_orig / N;
    int alt_peca = alt_orig / N;
    if (larg_peca < 1 || alt_peca < 1) {
        printf("Erro: Imagem pequena demais para N = %d.\n", N);
        stbi_image_free(img_orig);
        return 1;
    }

    printf("\nImagem carregada: %dx%d | Area util: %dx%d | Peca: %dx%d\n",
           larg_orig, alt_orig, larg_peca * N, alt_peca * N, larg_peca, alt_peca);

    Tabuleiro tab;
    inicializar_tabuleiro(&tab, N);

   salvar_imagem_tabuleiro(&tab, img_orig, larg_orig, larg_peca, alt_peca, "ImagensAparecer/00_estado_inicial_ordenado.png");

    passos_embaralhar = N * 4;
    embaralhar_tabuleiro(&tab, passos_embaralhar);

    printf("\n--- TABULEIRO EMBARALHADO (%d movimentos) ---\n", tab.qtd_mov);
    imprimir_tabuleiro_texto(&tab);
    executar_testes_integridade(&tab);
    salvar_imagem_tabuleiro(&tab, img_orig, larg_orig, larg_peca, alt_peca, "ImagensAparecer/01_embaralhado.png");

    printf("\n--- INICIANDO SOLUCAO PASSO A PASSO ---\n");
    int passo_atual = 1;

    for (int i = tab.qtd_mov - 1; i >= 0; i--) {
        Direcao mov_inverso = inverter_direcao(tab.historico[i]);
        
        mover_vazio(&tab, mov_inverso);

        printf("Passo %02d: Mover espaco vazio para %s\n", passo_atual, nome_direcao(mov_inverso));
        imprimir_tabuleiro_texto(&tab);

        char nome_saida[100];
       sprintf(nome_saida, "ImagensAparecer/passo_%03d.png", passo_atual);
        salvar_imagem_tabuleiro(&tab, img_orig, larg_orig, larg_peca, alt_peca, nome_saida);

        passo_atual++;
    }

    printf("=== QUEBRA-CABECA RESOLVIDO COM SUCESSO! ===\n");
    executar_testes_integridade(&tab);
printf("Confira todas as imagens geradas passo a passo dentro da pasta 'ImagensAparecer/'.\n");

    stbi_image_free(img_orig);
    return 0;
}