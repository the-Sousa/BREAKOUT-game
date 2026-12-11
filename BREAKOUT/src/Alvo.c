
#include "raylib/raylib.h"
#include "Alvo.h"

void desenharAlvo( Alvo *alvo ) {
    if ( alvo->hp > 0 ) {
        DrawRectangleRec( alvo->ret, alvo->cor );
    }
    
}

void desenharAlvos( Alvo *alvos, int quantidade ) {
    for ( int i = 0; i < quantidade; i++ ) {
        desenharAlvo( &alvos[i] );
    }
}

void resetarAlvos( Alvo *alvos, int lin, int col ) {
    Color cores[10] = {
        { GetRandomValue(0,255), GetRandomValue(0,255), GetRandomValue(0,255), 255 },
        { GetRandomValue(0,255), GetRandomValue(0,255), GetRandomValue(0,255), 255 },
        { GetRandomValue(0,255), GetRandomValue(0,255), GetRandomValue(0,255), 255 },
        { GetRandomValue(0,255), GetRandomValue(0,255), GetRandomValue(0,255), 255 },
        { GetRandomValue(0,255), GetRandomValue(0,255), GetRandomValue(0,255), 255 },
        { GetRandomValue(0,255), GetRandomValue(0,255), GetRandomValue(0,255), 255 },
        { GetRandomValue(0,255), GetRandomValue(0,255), GetRandomValue(0,255), 255 },
        { GetRandomValue(0,255), GetRandomValue(0,255), GetRandomValue(0,255), 255 },
        { GetRandomValue(0,255), GetRandomValue(0,255), GetRandomValue(0,255), 255 },
        { GetRandomValue(0,255), GetRandomValue(0,255), GetRandomValue(0,255), 255 }
    };

    int larguraAlvo = 80;
    int alturaAlvo = 20;
    int espaco = 5;

    int larguraTotal = larguraAlvo * col + espaco * ( col - 1 );
    int xIni = GetScreenWidth() / 2 - larguraTotal / 2;
    int yIni = 150;

    int vidas = lin;

    for ( int i = 0; i < lin; i++ ) {

        for ( int j = 0; j < col; j++ ) {

            int p = i * col + j;

            alvos[p] = (Alvo) {
                .ret = {
                    .x = xIni + j * ( larguraAlvo + espaco ),
                    .y = yIni + i * ( alturaAlvo + espaco ),
                    .width = larguraAlvo,
                    .height = alturaAlvo
                },
                .cor = cores[i],
                .hp = vidas
            };

        }
        vidas--;

    }
}

void desenharVidasAlvos( Alvo *alvos, int quantidade ) {

    for ( int i = 0; i < quantidade; i ++ ) {
        if ( alvos[i].hp > 0 ) {
            int tamanhoFonte = 20;
            int larguraTexto = MeasureText( TextFormat( "%d", alvos[i].hp ), tamanhoFonte );
            int x = alvos[i].ret.x + ( alvos[i].ret.width - larguraTexto ) / 2;
            int y = alvos[i].ret.y + ( alvos[i].ret.height - tamanhoFonte ) / 2;

            DrawText( TextFormat( "%d", alvos[i].hp ), x, y, tamanhoFonte, BLACK );  
        } 
    }
}