#ifndef INTERFACE_H
#define INTERFACE_H

#include <allegro5/allegro.h>
#include "arvore.h"

void desenhar_tabuleiro_allegro(No *estado, ALLEGRO_BITMAP *imagem,
                                int largura_janela, int altura_janela);

#endif
