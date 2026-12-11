#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>

#include "arvore.h"
#include "resolvedor.h"
#include "interface.h"

int main(int argc, char **argv) {
    srand(time(NULL));

    int n;
    char nome_imagem[200];
    char caminho_completo[260];

    printf("Digite a dimensao do tabuleiro N x N (ex: 3): ");
    fflush(stdout);
    if (scanf("%d", &n) != 1 || n < 2) {
        printf("Dimensao invalida!\n");
        return -1;
    }

    printf("Digite o nome da imagem na pasta assets (ex: gatobobo.jpg): ");
    fflush(stdout);
    scanf("%199s", nome_imagem);
    snprintf(caminho_completo, sizeof(caminho_completo), "assets/%s", nome_imagem);

    if (!al_init()) return -1;
    al_init_image_addon();
    al_init_primitives_addon();
    al_install_keyboard();
    al_install_mouse();

    int largura = 600, altura = 600;
    ALLEGRO_DISPLAY *janela = al_create_display(largura, altura);
    al_set_window_title(janela, "RachaCuca");

    ALLEGRO_BITMAP *imagem = al_load_bitmap(caminho_completo);
    if (!imagem) {
      
        imagem = al_load_bitmap(nome_imagem);
    }
    if (!imagem) {
        printf("Erro ao carregar imagem '%s'. Verifique a pasta assets/.\n", nome_imagem);
        al_destroy_display(janela);
        return -1;
    }

    No *estado_atual = criar_no(n);
    inicializar_resolvido(estado_atual);
    embaralhar_inicial(estado_atual);

    desenhar_tabuleiro_allegro(estado_atual, imagem, largura, altura);

    printf("\nComandos na janela:\n");
    printf("  [CLIQUE} --> Move as pecas livremente\n");
    printf("  [M] --> Movimentos para resolver a solução\n");
    printf("  [ESPACO] --> Desembaralhar movimentos\n\n");
    fflush(stdout);

    ALLEGRO_EVENT_QUEUE *fila_eventos = al_create_event_queue();
    al_register_event_source(fila_eventos, al_get_display_event_source(janela));
    al_register_event_source(fila_eventos, al_get_keyboard_event_source());
    al_register_event_source(fila_eventos, al_get_mouse_event_source());

    Pilha *solucao = NULL;
    int passo_atual = 0;
    int total_movimentos = 0;
    int rodando = 1;
    float margem = 20.0;
    float celula_w = (largura - 2 * margem) / n;
    float celula_h = (altura - 2 * margem) / n;

    while (rodando) {
        ALLEGRO_EVENT ev;
        al_wait_for_event(fila_eventos, &ev);

        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            rodando = 0;
        }
        else if (ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
            int col_clicada = (int)((ev.mouse.x - margem) / celula_w);
            int lin_clicada = (int)((ev.mouse.y - margem) / celula_h);

            if (lin_clicada >= 0 && lin_clicada < n && col_clicada >= 0 && col_clicada < n) {
                if (abs(lin_clicada - estado_atual->vazio_lin) + abs(col_clicada - estado_atual->vazio_col) == 1) {
                    estado_atual->tabuleiro[estado_atual->vazio_lin][estado_atual->vazio_col] = estado_atual->tabuleiro[lin_clicada][col_clicada];
                    estado_atual->tabuleiro[lin_clicada][col_clicada] = 0;
                    estado_atual->vazio_lin = lin_clicada;
                    estado_atual->vazio_col = col_clicada;

                    if (solucao != NULL) {
                        limpar_pilha(&solucao);
                        passo_atual = 0;
                        total_movimentos = 0;
                    }

                    desenhar_tabuleiro_allegro(estado_atual, imagem, largura, altura);
                }
            }
        }
        else if (ev.type == ALLEGRO_EVENT_KEY_DOWN) {
            int nova_lin = estado_atual->vazio_lin;
            int nova_col = estado_atual->vazio_col;
            int moveu_seta = 0;

            if (ev.keyboard.keycode == ALLEGRO_KEY_UP && estado_atual->vazio_lin + 1 < n) {
                nova_lin++; moveu_seta = 1;
            } else if (ev.keyboard.keycode == ALLEGRO_KEY_DOWN && estado_atual->vazio_lin - 1 >= 0) {
                nova_lin--; moveu_seta = 1;
            } else if (ev.keyboard.keycode == ALLEGRO_KEY_LEFT && estado_atual->vazio_col + 1 < n) {
                nova_col++; moveu_seta = 1;
            } else if (ev.keyboard.keycode == ALLEGRO_KEY_RIGHT && estado_atual->vazio_col - 1 >= 0) {
                nova_col--; moveu_seta = 1;
            }

            if (moveu_seta) {
                estado_atual->tabuleiro[estado_atual->vazio_lin][estado_atual->vazio_col] = estado_atual->tabuleiro[nova_lin][nova_col];
                estado_atual->tabuleiro[nova_lin][nova_col] = 0;
                estado_atual->vazio_lin = nova_lin;
                estado_atual->vazio_col = nova_col;

                if (solucao != NULL) {
                    limpar_pilha(&solucao);
                    passo_atual = 0;
                    total_movimentos = 0;
                }
                desenhar_tabuleiro_allegro(estado_atual, imagem, largura, altura);
            }
            else if (ev.keyboard.keycode == ALLEGRO_KEY_M) {
                if (solucao != NULL) {
                    limpar_pilha(&solucao);
                }
                solucao = resolver_racha_cuca(estado_atual);

                if (solucao != NULL) {
                    passo_atual = 0;
                    total_movimentos = solucao->tamanho;
                    printf("Quantidade de movimentos: %d\n", total_movimentos);
                    fflush(stdout);
                } else {
                    printf("Nao foi possivel encontrar solucao.\n");
                    fflush(stdout);
                }
            }
            else if (ev.keyboard.keycode == ALLEGRO_KEY_SPACE) {
                if (solucao != NULL && solucao->topo != NULL) {
                    estado_atual = desempilhar(solucao);
                    passo_atual++;
                    printf("Movimento %d de %d\n", passo_atual, total_movimentos);
                    fflush(stdout);
                    desenhar_tabuleiro_allegro(estado_atual, imagem, largura, altura);

                    if (solucao->topo == NULL) {
                        printf("Quebra-cabeca resolvido em %d movimentos!\n\n", total_movimentos);
                        fflush(stdout);
                        limpar_pilha(&solucao);
                        passo_atual = 0;
                        total_movimentos = 0;
                    }
                }
            }
        }
    }

    limpar_pilha(&solucao);
    al_destroy_event_queue(fila_eventos);
    al_destroy_bitmap(imagem);
    al_destroy_display(janela);

    return 0;
}