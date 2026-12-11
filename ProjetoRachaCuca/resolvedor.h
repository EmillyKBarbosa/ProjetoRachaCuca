#ifndef RESOLVEDOR_H
#define RESOLVEDOR_H

#include "arvore.h"

int calcular_manhattan(No *no);
int eh_objetivo(No *no);
Pilha* resolver_racha_cuca(No *estado_atual);

#endif