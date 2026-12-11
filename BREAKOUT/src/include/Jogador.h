#pragma once

#include "raylib/raylib.h"
#include "EstadoJogo.h"


typedef struct Jogador {
    Rectangle ret;
    float velocidadeBase;
    float velocidadeAtual;
    int vida;
    int score;
    Color cor;
} Jogador;

void atualizarVidaJogador(Jogador *j, bool update );
void resetarVidaScoreJogador( Jogador *j );
void atualizarScoreJogador( Jogador *j );
void entradaJogador( Jogador *j );
void atualizarJogador( Jogador *j, float delta );
void desenharJogador( Jogador *j );
void desenharScoreJogador( Jogador *j );
void desenharVidaJogador( Jogador *j, Texture2D heartTexture );

