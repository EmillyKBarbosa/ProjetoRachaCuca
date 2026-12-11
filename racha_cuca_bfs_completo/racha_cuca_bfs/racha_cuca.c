#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>

#include "arvore.h"
#include "resolvedor.h"
#include "interface.h"

int main(void) {
    srand(time(NULL));

    int n;
    char nome_imagem[200];
    char caminho_completo[260];

    printf("Digite a dimensao do tabuleiro N x N (ex: 3): ");
    if (scanf("%d", &n) != 1 || n < 2) {
        printf("Dimensao invalida!\n");
        return 1;
    }

    printf("Digite o nome da imagem (ex: gato.jpg): ");
    scanf("%199s", nome_imagem);

    snprintf(caminho_completo, sizeof(caminho_completo),
             "assets/%s", nome_imagem);

    if (!al_init()) {
        printf("Erro ao iniciar Allegro.\n");
        return 1;
    }

    al_init_image_addon();
    al_init_primitives_addon();
    al_install_keyboard();
    al_install_mouse();

    int largura = 600;
    int altura = 600;

    ALLEGRO_DISPLAY *janela = al_create_display(largura, altura);
    if (janela == NULL) {
        printf("Nao foi possivel criar a janela.\n");
        return 1;
    }

    al_set_window_title(janela, "Racha-Cuca");

    ALLEGRO_BITMAP *imagem = al_load_bitmap(caminho_completo);

    if (imagem == NULL) {
        imagem = al_load_bitmap(nome_imagem);
    }

    if (imagem == NULL) {
        printf("Erro ao carregar a imagem.\n");
        al_destroy_display(janela);
        return 1;
    }

    No *estado_atual = criar_no(n);
    if (estado_atual == NULL) {
        printf("Erro ao criar o tabuleiro.\n");
        al_destroy_bitmap(imagem);
        al_destroy_display(janela);
        return 1;
    }

    inicializar_resolvido(estado_atual);
    embaralhar_inicial(estado_atual);

    desenhar_tabuleiro_allegro(estado_atual, imagem, largura, altura);

    printf("\nComandos:\n");
    printf("Clique em uma peca vizinha ao espaco vazio para mover.\n");
    printf("[M] - Procurar solucao\n");
    printf("[ESPACO] - Mostrar proximo movimento da solucao\n");
    printf("[ESC] - Sair\n\n");

    ALLEGRO_EVENT_QUEUE *fila_eventos = al_create_event_queue();

    al_register_event_source(fila_eventos, al_get_display_event_source(janela));
    al_register_event_source(fila_eventos, al_get_keyboard_event_source());
    al_register_event_source(fila_eventos, al_get_mouse_event_source());

    Pilha *solucao = NULL;

    float margem = 20.0;
    float celula_w = (largura - 2 * margem) / n;
    float celula_h = (altura - 2 * margem) / n;

    int rodando = 1;

    while (rodando) {
        ALLEGRO_EVENT evento;
        al_wait_for_event(fila_eventos, &evento);

        if (evento.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            rodando = 0;
        }

        else if (evento.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
            if (evento.mouse.x >= margem && evento.mouse.x < largura - margem &&
                evento.mouse.y >= margem && evento.mouse.y < altura - margem) {

                int col = (int) ((evento.mouse.x - margem) / celula_w);
                int lin = (int) ((evento.mouse.y - margem) / celula_h);

                if (abs(lin - estado_atual->vazio_lin) + abs(col - estado_atual->vazio_col) == 1) {

                         estado_atual->tabuleiro[estado_atual->vazio_lin]
                                           [estado_atual->vazio_col] =
                        estado_atual->tabuleiro[lin][col];

                    estado_atual->tabuleiro[lin][col] = 0;

                    estado_atual->vazio_lin = lin;
                    estado_atual->vazio_col = col;

                    limpar_pilha(&solucao);

                    desenhar_tabuleiro_allegro(
                        estado_atual, imagem, largura, altura
                    );
                }
            }
        }

        else if (evento.type == ALLEGRO_EVENT_KEY_DOWN) {
            int nova_lin = estado_atual->vazio_lin;
            int nova_col = estado_atual->vazio_col;
            int moveu = 0;

            if (evento.keyboard.keycode == ALLEGRO_KEY_UP &&
                estado_atual->vazio_lin + 1 < n) {
                nova_lin++;
                moveu = 1;
            }
            else if (evento.keyboard.keycode == ALLEGRO_KEY_DOWN && estado_atual->vazio_lin - 1 >= 0) {
                nova_lin--;
                moveu = 1;
            }
            else if (evento.keyboard.keycode == ALLEGRO_KEY_LEFT && estado_atual->vazio_col + 1 < n) {
                nova_col++;
                moveu = 1;
            }
            else if (evento.keyboard.keycode == ALLEGRO_KEY_RIGHT && estado_atual->vazio_col - 1 >= 0) {
                nova_col--;
                moveu = 1;
            }

            if (moveu) {
                estado_atual->tabuleiro[estado_atual->vazio_lin][estado_atual->vazio_col] = estado_atual->tabuleiro[nova_lin][nova_col];

                estado_atual->tabuleiro[nova_lin][nova_col] = 0;

                estado_atual->vazio_lin = nova_lin;
                estado_atual->vazio_col = nova_col;

                limpar_pilha(&solucao);

                desenhar_tabuleiro_allegro(
                    estado_atual, imagem, largura, altura
                );
            }

            else if (evento.keyboard.keycode == ALLEGRO_KEY_M) {
                limpar_pilha(&solucao);

                printf("Procurando solucao...\n");

                solucao = resolver_racha_cuca(estado_atual);

                if (solucao == NULL) {
                    printf("Nao foi possivel encontrar a solucao.\n");
                }
                else if (solucao->tamanho == 0) {
                    printf("O tabuleiro ja esta resolvido!\n");
                    limpar_pilha(&solucao);
                }
                else {
                    printf("Solucao encontrada: %d movimentos.\n",
                           solucao->tamanho);
                    printf("Pressione ESPACO para avancar.\n");
                }
            }

            else if (evento.keyboard.keycode == ALLEGRO_KEY_SPACE) {
                if (solucao != NULL && solucao->topo != NULL) {
                    No *proximo = desempilhar(solucao);

                    liberar_no(estado_atual);
                    estado_atual = proximo;

                    desenhar_tabuleiro_allegro(
                        estado_atual, imagem, largura, altura
                    );

                    if (solucao->topo == NULL) {
                        printf("Quebra-cabeca resolvido!\n");
                        limpar_pilha(&solucao);
                    }
                }
            }

            else if (evento.keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
                rodando = 0;
            }
        }
    }

    limpar_pilha(&solucao);
    liberar_no(estado_atual);

    al_destroy_event_queue(fila_eventos);
    al_destroy_bitmap(imagem);
    al_destroy_display(janela);

    return 0;
}
