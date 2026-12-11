#pragma once

#include "raylib/raylib.h"
#include "Jogador.h"

typedef struct Bolinha {
    Vector2 centro;
    Vector2 vel;
    float raio;
    int dano;
    bool buffada;
    Color cor;

} Bolinha;

void atualizarBolinha( Bolinha *bolinha, float delta );
void desenharBolinha( Bolinha *bolinha );
void updateBolinha( Bolinha *bolinha );
void resetarBolinha( Bolinha *bolinha, Jogador *jogador );