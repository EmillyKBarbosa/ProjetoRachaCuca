#include <allegro5/allegro_primitives.h>
#include "interface.h"

void desenhar_tabuleiro_allegro(No *estado, ALLEGRO_BITMAP *imagem,
                                int largura_janela, int altura_janela) {
    al_clear_to_color(al_map_rgb(240, 240, 240));

    int n = estado->n;

    float img_w = al_get_bitmap_width(imagem);
    float img_h = al_get_bitmap_height(imagem);

    float recorte_w = img_w / n;
    float recorte_h = img_h / n;

    float margem = 20.0;
    float area_w = largura_janela - 2 * margem;
    float area_h = altura_janela - 2 * margem;

    float celula_w = area_w / n;
    float celula_h = area_h / n;

    for (int lin = 0; lin < n; lin++) {
        for (int col = 0; col < n; col++) {
            int peca = estado->tabuleiro[lin][col];

            float dest_x = margem + col * celula_w;
            float dest_y = margem + lin * celula_h;

            if (peca == 0) {
                al_draw_filled_rectangle(
                    dest_x, dest_y,
                    dest_x + celula_w, dest_y + celula_h,
                    al_map_rgb(255, 255, 255)
                );
            } else {
                int indice = peca - 1;
                int origem_lin = indice / n;
                int origem_col = indice % n;

                float src_x = origem_col * recorte_w;
                float src_y = origem_lin * recorte_h;

                al_draw_scaled_bitmap(
                    imagem,
                    src_x, src_y, recorte_w, recorte_h,
                    dest_x, dest_y, celula_w, celula_h,
                    0
                );
            }

            al_draw_rectangle(
                dest_x, dest_y,
                dest_x + celula_w, dest_y + celula_h,
                al_map_rgb(255, 255, 255), 2.0
            );
        }
    }

    al_flip_display();
}
