/**
 * @file GameWorld.c
 * @author Prof. Dr. David Buzatto
 * @brief GameWorld implementation.
 * 
 * @copyright Copyright (c) 2026
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "raylib/raylib.h"
//#include "raylib/raymath.h"
//#define RAYGUI_IMPLEMENTATION    // to use raygui, comment these three lines.
//#include "raylib/raygui.h"       // other compilation units must only include
//#undef RAYGUI_IMPLEMENTATION     // raygui.h

#include "GameWorld.h"
#include "Alvo.h"
#include "Jogador.h"
#include "Bolinha.h"
#include "ResourceManager.h"



void resolverColisaoBolinhaAlvos( Bolinha *b, Alvo *alvos, int quantidade, Jogador *j  );
void resolverColisaoJogadorBolinha( Bolinha *b, Jogador *j );


/**
 * @brief Creates a dinamically allocated GameWorld struct instance.
 */
GameWorld *createGameWorld( void ) {

    GameWorld *gw = (GameWorld*) malloc( sizeof( GameWorld ) );

    gw->heartTexture = LoadTexture("vidaN.png");

    gw->estado = INICIO;

    int larguraJogador = 150;
    int alturaJogador = 20;

    gw->jogador = ( Jogador )  {
        .ret = { GetScreenWidth()/2 - larguraJogador/2,
                 GetScreenHeight() - 3*alturaJogador,
                 larguraJogador, 
                 alturaJogador },
        .velocidadeBase = 265,
        .velocidadeAtual = 0,
        .score = 0,
        .vida = 3,
        .cor = WHITE
    };

    gw->bolinha = ( Bolinha )  {
        .centro = { GetScreenWidth()/2,
                    gw->jogador.ret.y - gw->jogador.ret.width 
        },
        .raio = 10.0f,
        .vel = { 300, -300 },
        .dano = 1,
        .buffada = false,
        .cor = WHITE
    };

    gw->lin = 10;
    gw->col = 6;

    gw->alvos = ( Alvo* ) malloc( sizeof( Alvo ) * gw->lin * gw->col );
  
    resetarAlvos( gw->alvos, gw->lin, gw->col );

    return gw;

}

/**
 * @brief Destroys a GameWindow object and its dependecies.
 */
void destroyGameWorld( GameWorld *gw ) {
    free( gw );
}

/**
 * @brief Reads user input and updates the state of the game.
 */
void updateGameWorld( GameWorld *gw, float delta ) {

    verificaTerminoJogo( &gw->estado, gw->jogador.vida, gw->jogador.score, gw->lin*gw->col ); // se o jogo acabou, estado vai recerb GAME_OVER ou WIN
                                                                       // essa função verifica se algum dos dois casos acontece

        if ( gw->estado == WIN || gw->estado == GAME_OVER) {
            if ( IsKeyPressed(KEY_R) ) {
                // implementar reset do game
                resetarBolinha( &gw->bolinha, &gw->jogador ); // reseta bolinha
                resetarAlvos( gw->alvos, gw->lin, gw->col ); // reseta alvos
                resetarVidaScoreJogador( &gw->jogador ); // reseta vida e score do jogador
                gw->estado = INICIO; // game volta para o estado inicial
            }
            
        }
        if ( gw->estado == INICIO ) {
            if ( IsKeyPressed( KEY_SPACE ) ) {
                gw->estado = JOGANDO;
            }
        }

        else if ( gw->estado == JOGANDO ) {
            entradaJogador( &gw->jogador );
            atualizarJogador( &gw->jogador, delta ); 
            atualizarBolinha( &gw->bolinha, delta );

            if ( gw->bolinha.centro.y + gw->bolinha.raio >= GetScreenHeight() ) { // player perde vida e estado do jogo passa a ser AGUARDANDO
                
                gw->estado = AGUARDANDO;
                // implementar função perder vida (caso a bolinha estiver em update, jogador perde 2 vidas)
                
                atualizarVidaJogador( &gw->jogador, gw->bolinha.buffada); // tive que fazer isso pois
                                                                          // nao consegui colocar um tipo Bolinha como parametro em Jogador.h
            }

            resolverColisaoBolinhaAlvos( &gw->bolinha, gw->alvos, gw->lin * gw->col, &gw->jogador );
            resolverColisaoJogadorBolinha( &gw->bolinha, &gw->jogador );
        }
        else if ( gw->estado == AGUARDANDO ) {
            if ( IsKeyPressed( KEY_SPACE ) ) {
                resetarBolinha( &gw->bolinha, &gw->jogador );
                gw->estado = JOGANDO;
            }
        }
    }

/**
 * @brief Draws the state of the game.
 */
void drawGameWorld( GameWorld *gw ) {

    BeginDrawing();
    ClearBackground( BLACK );

    desenharJogador( &gw->jogador );
    desenharBolinha( &gw->bolinha );
    desenharAlvos( gw->alvos, gw->lin * gw->col );
    desenharVidasAlvos( gw->alvos, gw->lin * gw->col );

    desenharVidaJogador( &gw->jogador, gw->heartTexture );
    desenharScoreJogador( &gw->jogador );

    imprimirInformacaoTela( gw->estado );

    EndDrawing();

}

void resolverColisaoBolinhaAlvos( Bolinha *b, Alvo *alvos, int quantidade, Jogador *j ) {
    for ( int i = 0; i < quantidade; i++ ) {
        Alvo *alvo = &alvos[i];

        // guarda se a bolinha já estava buffada ANTES da colisão
        bool estavaBuffada = b->buffada;

        // verifica se ainda tem vida (hp > 0) e se a bolinha colidiu com seu retângulo
        if ( alvo->hp > 0 && CheckCollisionCircleRec( b->centro, b->raio, alvo->ret ) ) {

            // perde um ponto de vida
            alvo->hp = alvo->hp - b->dano;

            if ( alvo->hp <= 0 ) { // update na bolinha caso ela "mate" um alvo
                alvo->hp = 0;
                // atualizar score
                atualizarScoreJogador( j );
                updateBolinha( b );
            }
            // se ela já estava buffada antes desta colisão,
            // significa que acabou de gastar o buff
            if ( estavaBuffada ) { // volta ao normal após a próx colisão
                b->dano = 1;
                b->raio = 10.0f;
                b->cor = WHITE;
                b->buffada = false;
            }

            // reposicionamento e espelhamento apropriado da velocidade da bolinha

            // coordenada do centro do alvo
            float centroAlvoX = alvo->ret.x + alvo->ret.width / 2.0f;
            float centroAlvoY = alvo->ret.y + alvo->ret.height / 2.0f;

            // calcula a sobreposição (penetração) da bolinha em cada eixo
            // o menor overlap indica por qual face a bolinha entrou de fato
            float overlapX = ( b->raio + alvo->ret.width / 2.0f ) -
                            fabs( b->centro.x - centroAlvoX );

            float overlapY = ( b->raio + alvo->ret.height / 2.0f ) -
                            fabs( b->centro.y - centroAlvoY );

            if ( overlapX < overlapY ) {

                // colisão lateral (esquerda ou direita): empurra em X e espelha vel.x
                if ( b->centro.x < centroAlvoX ) {
                    b->centro.x = alvo->ret.x - b->raio;              // sai pela esquerda
                } else {
                    b->centro.x = alvo->ret.x + alvo->ret.width + b->raio; // sai pela direita
                }

                b->vel.x = -b->vel.x;

            } else {

                // colisão topo/base: empurra em Y e espelha vel.y
                if ( b->centro.y < centroAlvoY ) {
                    b->centro.y = alvo->ret.y - b->raio; // sai por cima
                } else {
                    b->centro.y = alvo->ret.y + alvo->ret.height + b->raio; // sai por baixo
                }

                b->vel.y = -b->vel.y;

            }

        }
    }
}

void resolverColisaoJogadorBolinha( Bolinha *b, Jogador *j ) {
    if ( CheckCollisionCircleRec( b->centro, b->raio, j->ret ) ) {

        float quina = 15.0f;

        if (b->centro.x <= j->ret.x + quina && b->vel.x > 0) { // bolinha vindo da esquerda e batendo na quina da esquerda
            b->vel.x = - b->vel.x; // troco apenas a direção em x
        }

        if (b->centro.x >= j->ret.x + j->ret.width - quina && b->vel.x < 0) { // bolinha vindo da direita e batendo na quina da direita
            b->vel.x = - b->vel.x;
        }

        b->centro.y = j->ret.y - b->raio;
        b->vel.y = - b->vel.y;
    }
}
