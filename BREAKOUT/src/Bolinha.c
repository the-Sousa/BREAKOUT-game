
#include "raylib/raylib.h"
#include "Bolinha.h"
#include "Jogador.h"

void resetarBolinha( Bolinha *bolinha, Jogador *jogador ) {
    bolinha->centro.x = jogador->ret.x + jogador->ret.width / 2;

    bolinha->centro.y = jogador->ret.y - bolinha->raio - 5;

    bolinha->vel.x = 300;
    bolinha->vel.y = -300;

    bolinha->raio = 10.0f;
    bolinha->dano = 1;
    bolinha->buffada = false;
    bolinha->cor = WHITE;
}

void atualizarBolinha( Bolinha *bolinha, float delta ) {
    bolinha->centro.x += bolinha->vel.x * delta;
    bolinha->centro.y += bolinha->vel.y * delta;

    if ( bolinha->centro.x + bolinha->raio >= GetScreenWidth() ) { 
        bolinha->centro.x = GetScreenWidth() - bolinha->raio;
        bolinha->vel.x = - bolinha->vel.x;
    }
    else if ( bolinha->centro.x - bolinha->raio <= 0 ) {
        bolinha->centro.x = bolinha->raio;
        bolinha->vel.x = - bolinha->vel.x;
    }

    if ( bolinha->centro.y + bolinha->raio >= GetScreenHeight() ) { 
        bolinha->centro.y = GetScreenHeight() - bolinha->raio;
        bolinha->vel.y = - bolinha->vel.y;
    }
    else if ( bolinha->centro.y - bolinha->raio <= 0 ) {
        bolinha->centro.y = bolinha->raio;
        bolinha->vel.y = - bolinha->vel.y;
    }
}

void updateBolinha( Bolinha *bolinha ) {
    bolinha->buffada = true;
    bolinha->dano = 5;
    bolinha->raio = 15.0f;
    bolinha->cor = RED;
}

void desenharBolinha( Bolinha *bolinha ) {
    DrawCircleV( bolinha->centro, bolinha->raio, bolinha->cor );
}