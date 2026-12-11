#include <stdlib.h>

#include "raylib/raylib.h"

#include "Jogador.h"
#include "Bolinha.h"


void resetarVidaScoreJogador( Jogador *j ) {
    j->vida = 3;
    j->score = 0;
}

void entradaJogador( Jogador *j ) {
    // resolver problema de apertar as duas setas
    int esquerda = IsKeyDown(KEY_LEFT) ? -1 : 0;
    int direita = IsKeyDown(KEY_RIGHT) ? 1 : 0;
    int movimento = esquerda + direita;

    j->velocidadeAtual = j->velocidadeBase * movimento; // substitui os ifs abaixo

    // if ( IsKeyDown(KEY_LEFT) ) {
    //     j->velocidadeAtual = - j->velocidadeBase;
    // }
    // else if ( IsKeyDown(KEY_RIGHT) ) {
    //     j->velocidadeAtual =  j->velocidadeBase;
    // }
    // else {
    //     j->velocidadeAtual = 0;
    // }
}

void atualizarJogador( Jogador *j, float delta ) {
    j->ret.x += j->velocidadeAtual * delta;

    if ( j->ret.x <= 0 ) {
        j->ret.x = 0;
    }
    else if ( j->ret.x + j->ret.width >= GetScreenWidth() ) {
        j->ret.x = GetScreenWidth() - j->ret.width;
    }
}

void desenharJogador( Jogador *j ) {
    DrawRectangleRec( j->ret, j->cor );
}

void desenharScoreJogador( Jogador *j ) {
    const char *pontuacao = TextFormat( "SCORE: %d", j->score );
    DrawText( pontuacao, 30, 50, 20, GREEN );
    
}

void desenharVidaJogador( Jogador *j, Texture2D heartTexture ) {
    const char *vidas = TextFormat( "VIDAS:");
    DrawText( vidas, 30, 25, 20, RED );
    for (int i = 0; i < j->vida; i++) {
        DrawTextureEx(
            heartTexture,
            (Vector2){100 + i * 25, 20},
            0.0f,
            0.03f,
            WHITE
        );
    }
}

void atualizarVidaJogador( Jogador *j, bool update ) {
    if ( j->vida > 0 ) {
        if ( update ) {
            j->vida = j->vida - 2;
        }
        else {
            j->vida --;
        }
    }
}

void atualizarScoreJogador( Jogador *j ) {
    j->score += 10;
    // talvez implementar um sound coin:
}

