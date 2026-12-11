#pragma once

#include "raylib/raylib.h"

typedef struct Alvo {
    Rectangle ret;
    Color cor;
    int hp; // vida

} Alvo;

void desenharAlvo( Alvo *alvo );
void desenharAlvos( Alvo *alvos, int quantidade );
void desenharVidasAlvos( Alvo *alvos, int quantidade );
void resetarAlvos( Alvo *alvos, int lin, int col );
