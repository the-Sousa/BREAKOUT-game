#pragma once

#include "raylib/raylib.h"

typedef enum EstadoJogo {
    INICIO,
    AGUARDANDO,
    JOGANDO,
    GAME_OVER,
    WIN

} EstadoJogo;

void imprimirInformacaoTela( EstadoJogo estado );
void verificaTerminoJogo( EstadoJogo *estado, int vida, int score, int quantAlvos );
