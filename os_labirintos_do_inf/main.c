/*******************************************************************************************
TRABALHO FINAL
ALGORITMOS E PROGRAMAÇÃO
TURMA A - 2023/1

Adriel de Souza, 00579100
João Pedro <...>, <...>

********************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "raylib.h"

#define LARGURA_TELA 900
#define ALTURA_TELA 960
#define MAPA_TAM 25

//Colocar prototipos

typedef struct Game {
    unsigned int cenaAtual;
    unsigned int itemSelecionado;
    unsigned int sair;

    Camera2D camera;
    char mapa[MAPA_TAM][MAPA_TAM];
} Game;

typedef struct Player {
    unsigned int qtdeBombas;
    unsigned int tempo_atual;
    unsigned int creditos_atual;
    unsigned int vida_atual;

    unsigned int pontuacao;
    unsigned int pontuacao_dados[4];
    // 0 é um número maior que a quantidade de créditos necessários para passar
    // qualquer labirinto, 1 é a quantidade de labirintos terminados 2 o total
    // de créditos acumulados ao longo do jogo 3 o tempo total consumido durante
    // o jogo.
} Player;

Game Jogo;
Player Jogador;

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void) {
    // Inicizalizações
    //--------------------------------------------------------------------------------------

    InitWindow(LARGURA_TELA, ALTURA_TELA, "Os Labirintos do INF");

    Jogo.camera = (Camera2D){(Vector2){0, 0}, (Vector2){0, 0}, 0.0, 1.0};
    Jogo.cenaAtual = 0;
    Jogo.itemSelecionado = 0;

    // Carregamento de recursos
    //--------------------------------------------------------------------------------------

    SetTargetFPS(15);  // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    // Loop do jogo - Main game loop
    while ((!WindowShouldClose() || IsKeyPressed(KEY_ESCAPE)) && !Jogo.sair) {
        desenharJogoPrincipal();
    }

    // Desinicialização
    //--------------------------------------------------------------------------------------

    CloseWindow();  // Fecha a janela
    //--------------------------------------------------------------------------------------

    return 0;
}

void desenharJogoPrincipal() {
    Jogo.camera.offset = (Vector2){0, 0};

    BeginDrawing();
    BeginMode2D(Jogo.camera);

    switch (Jogo.cenaAtual) {
        case 0:
            menuPrincipal();
            break;
        case 1:
            menuNovoJogo();
            break;
        case 2:
            menuCarregarJogo();
            break;
        case 10:
            loopJogo();
            break;
        case 5:
            Jogo.sair = 1;
            break;
    }

    EndDrawing();
    EndMode2D();
}

void menuPrincipal() {
    // Navegar entre as opções
    if (IsKeyPressed(KEY_UP)) Jogo.itemSelecionado--;
    if (IsKeyPressed(KEY_DOWN)) Jogo.itemSelecionado++;
    Jogo.itemSelecionado %= 4;

    // Se prescionar enter ou espaço, altre o menu
    if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER))
        Jogo.cenaAtual = 1 + Jogo.itemSelecionado;

    // Desenhar o menu
    ClearBackground(BLACK);
    DrawText("Os labirintos do INF", 200, 100, 60, WHITE);
    DrawText("Iniciar novo jogo", 100, 600, 45,
             Jogo.itemSelecionado == 0 ? RED : WHITE);
    DrawText("Carregar um jogo", 100, 650, 40,
             Jogo.itemSelecionado == 1 ? RED : WHITE);
    DrawText("Sobre", 100, 710, 40, Jogo.itemSelecionado == 2 ? RED : WHITE);
    DrawText("Sair", 100, 760, 40, Jogo.itemSelecionado == 3 ? RED : WHITE);
}

void menuNovoJogo() {
    if (IsKeyPressed(KEY_ESCAPE)) Jogo.cenaAtual = 0;
    ClearBackground(RED);

    carregarMapa(Jogo.mapa, "001");
    Jogo.cenaAtual = 10;
}
void menuCarregarJogo() {
    if (IsKeyPressed(KEY_ESCAPE)) Jogo.cenaAtual = 0;
    ClearBackground(YELLOW);
}
void menuSobre() {
    if (IsKeyPressed(KEY_ESCAPE)) Jogo.cenaAtual = 0;
    ClearBackground(GREEN);
}

void loopJogo() {
    int x, y;

    ClearBackground(BLACK);

    for (x = 0; x < MAPA_TAM; x++) {
        for (y = 0; y < MAPA_TAM; y++) {
            DrawText(TextFormat("%c", Jogo.mapa[y][x]), x*36, y*36, 15, WHITE);
        }
    }
}

void atualizarPontuacao(Player *j) {
    j->pontuacao = 10 * j->pontuacao_dados[0] * j->pontuacao_dados[1] *
                   (j->pontuacao_dados[2] / j->pontuacao_dados[3]);
}

/*

FUNÇÃO UTILITÁRIAS

*/

void carregarMapa(char m[MAPA_TAM][MAPA_TAM], char *nome) {
    // by: adsouza

    FILE *arquivo;
    int i;

    char file[50] = "./data/mazes/";
    strcat(file, nome);
    strcat(file, ".txt");

    // Abre o arquivo
    arquivo = fopen(file, "r");
    if (arquivo == NULL) perror("Error opening file");

    for (i = 0; i < MAPA_TAM; i++) {
        if (fgets(m[i], MAPA_TAM+2, arquivo) == NULL)
            perror("Erro carregando o mapa");
    }

    // Fechar o arquivo
    fclose(arquivo);
}
