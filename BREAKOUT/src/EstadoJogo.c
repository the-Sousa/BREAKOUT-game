
#include "raylib/raylib.h"
#include "EstadoJogo.h"
#include "Jogador.h"



void imprimirInformacaoTela( EstadoJogo estado ) {
    int tamanhoFonte = 20;
    int tamanhoFonte2 = 50; // utilizar para exibir mensagens de termino de jogo (por isso utilizar fonte maior)
    
    if ( estado == INICIO ) {
        const char texto[] = "PRESS 'SPACE' TO START";
        DrawText( texto, GetScreenWidth() / 2 - MeasureText( texto, tamanhoFonte ) / 2, 100, tamanhoFonte, WHITE);
    }
    else if ( estado == AGUARDANDO ) {
        const char texto[] = "PRESS \"SPACE\" TO CONTINUE";
        DrawText( texto, GetScreenWidth() / 2 - MeasureText( texto, tamanhoFonte ) / 2, 100, tamanhoFonte, WHITE);
    }
    else if ( estado == GAME_OVER ) { // precisa implementar msg e funcionalidade de restart
        const char texto[] = "GAME OVER!!!";
        int yGameOver = 430;

        DrawText(
            texto,
            GetScreenWidth() / 2 - MeasureText(texto, tamanhoFonte2) / 2,
            yGameOver,
            tamanhoFonte2,
            RED
        );

        const char restart[] = "PRESS 'R' TO RESTART";
        int msgRestart = 15;

        DrawText(
            restart,
            GetScreenWidth() / 2 - MeasureText(restart, msgRestart) / 2,
            yGameOver + tamanhoFonte2 + 5,
            msgRestart,
            BLUE
        );
    }
    else if ( estado == WIN ) { // precisa implementar msg e funcionalidade de restart
        const char texto[] = "VICTORY!!!";
        int yVictory = GetScreenHeight() / 2 - tamanhoFonte2 / 2;

        DrawText(
            texto,
            GetScreenWidth() / 2 - MeasureText(texto, tamanhoFonte2) / 2,
            yVictory,
            tamanhoFonte2,
            GREEN
        );

        const char restart[] = "PRESS 'R' TO RESTART";
        int msgRestart = 15;

        DrawText(
            restart,
            GetScreenWidth() / 2 - MeasureText(restart, msgRestart) / 2,
            yVictory + tamanhoFonte2 + 5,
            msgRestart,
            BLUE
        );
    }
}

void verificaTerminoJogo( EstadoJogo *estado, int vida, int score, int quantAlvos ) { // jogo termina OU com o game over OU com a vitória
    if ( vida <= 0 ) {
        *estado = GAME_OVER;
    }

    if ( score >= (quantAlvos*10) ) { // vezes 10 porque cada alvo destruido ganha 10 de score
        *estado = WIN;  
    }
   
}

