/*******************************************************************************************
TRABALHO FINAL
ALGORITMOS E PROGRAMAÇÃO
TURMA A - 2023/1

ADRIEL DE SOUZA, 00579100
JOÃO PEDRO MÜLLER ALVARENGA, 00577252

********************************************************************************************/

// DEPENDÊNCIAS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "raylib.h"

// CONSTANTES

#define LARGURA_TELA 1044
#define ALTURA_TELA 900
#define TAM_LAB 100
#define MAX_LABS 100
#define TEXTURE_SIZE 16
#define TEXTURE_SCALE 1
#define MAX_NOME_JOGADOR 16
#define MAX_PERGUNTA 300
#define MAX_OPTS 6
#define MAX_OPTLEN 150
#define MAX_PROFESSORES_POR_LAB 75
#define TAXA_ATUALIZACAO_PROFESSOR 1  // Quanto maior, mais lento
#define MAX_COLEGAS_POR_LAB 50

#define C_YELLOW \
    (Color) { 237, 176, 0, 255 }
#define BLOCK_VECTOR \
    (Vector2) { BLOCK_SIZE, BLOCK_SIZE }

#define SCREENWIDTH 992
#define SCREENHEIGHT 800
#define BLOCK_SIZE GetScreenHeight() / 50

// ESTRUTURAS

typedef struct TexturesList {
    Texture2D aluno;
    Texture2D colega;
    Texture2D credito;
    Texture2D livre;
    Texture2D menu_creditos;
    Texture2D menu_tempo;
    Texture2D menu_vidas;
    Texture2D parede;
    Texture2D professor;
    Texture2D relogio;
    Texture2D saida;
    Texture2D vida;
    Texture2D jogador;
} TexturesList;

typedef struct SoundList {
    Sound hit;
    Sound select;
    Sound pickup;
    Sound powerup;
    Sound select_m;
    Sound blocked;
    Sound plusTime;
    // Sound fim_labirinto;

} SoundList;

typedef struct Question {
    char pergunta[MAX_PERGUNTA + 1];
    int n_alternativas;
    int respostas_correta;
    char alternativas[MAX_OPTS][MAX_OPTLEN];
    int ja_respondida;
} Question;

typedef struct Professor {
    Vector2 pos;
    Vector2 dpos;
    int ativo;  // Se já estiver respondido
} Professor;

typedef struct Player {
    char nome[MAX_NOME_JOGADOR + 1];
    int vidas;

    float tempoMapa;
    float tempoTotal;

    int creditosMapa;
    int creditosTotal;

    Vector2 pos;

    int pontuacao;
} Player;

typedef struct Game {
    int cenaAtual;
    int itemSelecionado;
    int faseAtual;
    int sair;
    char mensagem[MAX_OPTLEN];
    Camera2D camera;

    TexturesList texturas;
    SoundList sons;

    Professor professores[MAX_PROFESSORES_POR_LAB + 1];
    int qtdeProfessores;
    Question *perguntas;
    int qtdePerguntas;
    int perguntaAtual;
    int origemPergunta;  // Se 1 vem de professor, se 2 vem colega
    Vector2 origemPerguntaPos;

    char labirintos[MAX_LABS][TAM_LAB][TAM_LAB];
    int qtdeLabirintos;
    int labirintoAtual;
    int nivel;
    int dificuldade;
    int creditosNecessarios;
    int tempoMaximo;

    Player Jogador;
} Game;

enum CENAS {
    CENA_MENU_PRINCIPAL,
    CENA_MENU_NOVOJOGO1,
    CENA_MENU_NOVOJOGO2,
    CENA_MENU_CARREGAR,
    CENA_MENU_SALVAR,
    CENA_MENU_SOBRE,
    CENA_MENU_PAUSE,
    CENA_PERGUNTA,
    CENA_LABIRINTO,
    CENAESPECIAL_PERDEUVIDA,
    CENAESPECIAL_GAMEOVER
};

// PROTOTIPOS
Vector2 vectorAdd(Vector2, Vector2);
Vector2 vectorSub(Vector2, Vector2);
Vector2 vectorMult(Vector2, Vector2);
void DrawTextureAutoScale(Texture2D texture, Vector2 position, float rotation,
                          float maxWidth, Color tint);
Vector2 obterInicioLabirinto(char[TAM_LAB][TAM_LAB]);
// adicionar aqui depois

int main() {
    // Incializações
    InitWindow(SCREENWIDTH, SCREENHEIGHT, "Os Labirintos do INF");

    InitAudioDevice();
    srand(time(NULL));
    SetTargetFPS(15);
    Game Jogo = {0};
    Jogo.camera.zoom = 1;

    // Carregamento de recursos
    carregarRecursos(&Jogo);

    // Loop do jogo - Main game loop
    while (!Jogo.sair) {
        BeginDrawing();

        desenharJogoPrincipal(&Jogo);

        EndDrawing();
    }

    menuEspecialSaindo("descarregando recursos...");  // Exibe a mensagem saida
    encerrarJogo(&Jogo);                              // Encerra o jogo

    CloseWindow();  // Fecha a janela

    return 0;
}

void desenharJogoPrincipal(Game *Jogo) {
    switch (Jogo->cenaAtual) {
        case -1:
            Jogo->sair = 1;
            break;
        case CENA_MENU_PRINCIPAL:
            menuPrincipal(Jogo);
            break;
        case CENA_MENU_NOVOJOGO1:
            menuNovoJogo(Jogo);
            break;
        case CENA_MENU_NOVOJOGO2:
            menuNovoJogo(Jogo);
            break;
        case CENA_MENU_CARREGAR:
            menuCarregarJogo(Jogo);
            break;
        case CENA_MENU_SOBRE:
            menuSobre(Jogo);
            break;
        case CENA_MENU_PAUSE:
            menuPause(Jogo);
            break;
        case CENA_LABIRINTO:
            loopJogo(Jogo);
            break;
        case CENA_PERGUNTA:
            cenaPergunta(Jogo);
            break;
        case CENAESPECIAL_PERDEUVIDA:
            cenaEspecialPerdeuVida(Jogo);
            break;
    }
}

void loopJogo(Game *Jogo) {
    int meioSidebar = BLOCK_SIZE * 56;
    int tempoRestante;

    if (IsKeyPressed(KEY_ESCAPE) || !IsWindowFocused())
        mudarCena(Jogo, CENA_MENU_PAUSE);

    // Verifica onde se encontra o jogador e move a origem do camera
    switch (obterQuadrante(Jogo->Jogador.pos, TAM_LAB, TAM_LAB)) {
        case 1:
            Jogo->camera.offset = (Vector2){BLOCK_SIZE * -50, 0};
            break;
        case 2:
            Jogo->camera.offset = (Vector2){0, 0};
            break;
        case 3:
            Jogo->camera.offset = (Vector2){0, BLOCK_SIZE * -50};
            break;
        case 4:
            Jogo->camera.offset = (Vector2){BLOCK_SIZE * -50, BLOCK_SIZE * -50};
            break;
    }

    // Move o jogador
    atualizarJogador(Jogo);
    tempoRestante = Jogo->tempoMaximo - Jogo->Jogador.tempoMapa;

    // #DEBUG
    if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyDown(KEY_ENTER)) {
        Jogo->nivel++;
        iniciarLabirinto(Jogo);
    };

    // Atualiza os professores
    atualizarProfessores(Jogo);

    // Desenha o labirinto
    ClearBackground(BLACK);
    desenharLabirinto(Jogo);

    // Se o jogador estiver em uma celula 'S' e não tiver crédtios suficientes
    if (Jogo->labirintos[Jogo->labirintoAtual][(int)Jogo->Jogador.pos.y]
                        [(int)Jogo->Jogador.pos.x] == 'S' &&
        Jogo->Jogador.creditosMapa < Jogo->creditosNecessarios) {
        DrawTextCenter(
            "Você não tem créditos suficientes para sair do labirinto!",
            SCREENWIDTH / 2 - BLOCK_SIZE * 5, SCREENHEIGHT / 5, BLOCK_SIZE * 2,
            RED);
    }

    // Desenha a barra lateral
    DrawRectangle(BLOCK_SIZE * 50, 0, BLOCK_SIZE * 12, BLOCK_SIZE * 50, BLACK);

    DrawTextCenter("Labirinto", meioSidebar, BLOCK_SIZE * 1, BLOCK_SIZE * 2,
                   GRAY);
    DrawTextCenter(TextFormat("%d", Jogo->nivel), meioSidebar, BLOCK_SIZE * 4,
                   BLOCK_SIZE * 4, WHITE);

    DrawTextCenter(TextFormat("%.2d:%.2d", (int)tempoRestante / 60,
                              (int)tempoRestante % 60),
                   meioSidebar, BLOCK_SIZE * 10, BLOCK_SIZE * 3, C_YELLOW);
    DrawTextCenter("Tempo restante", meioSidebar, BLOCK_SIZE * 13,
                   BLOCK_SIZE * 1, GRAY);

    DrawTextCenter(TextFormat("%d/%d", Jogo->Jogador.creditosMapa,
                              Jogo->creditosNecessarios),
                   meioSidebar, BLOCK_SIZE * 16, (int)(BLOCK_SIZE * 2.5),
                   C_YELLOW);
    DrawTextCenter("Créditos", meioSidebar, BLOCK_SIZE * 19, BLOCK_SIZE * 1,
                   C_YELLOW);

    // Desenha o minimapa
    desenharMiniMapa(Jogo->labirintos[Jogo->labirintoAtual], Jogo->Jogador.pos,
                     BLOCK_SIZE * 50, BLOCK_SIZE * 38, BLOCK_SIZE * 12);
}

void popularLabirinto(Game *Jogo) {
    int i, qCreditos, qProfessores, qVidas, qRelogios;
        TraceLog(LOG_INFO, "DEBUG12");

    // Calcula a quantidade de CREDITOS que serão espalhados pelo labirinto
    qCreditos = 4 + Jogo->nivel * (Jogo->dificuldade + 1.5) +
                (Jogo->dificuldade - 1) * 3 +
                (rand() % (Jogo->dificuldade)) * 4;
    qCreditos = fmin(qCreditos, TAM_LAB * 5);
    Jogo->creditosNecessarios = qCreditos * 0.8;

    // Calcula a quantidade de VIDAS que serão espalhados pelo laibirinto
    qVidas = 10 / Jogo->nivel + (rand() % (5 - Jogo->dificuldade)) * 2;
    qVidas = fmax(3 - Jogo->dificuldade, qVidas);
    if (qVidas < 0 || Jogo->dificuldade == 4) qVidas = 0;

    // Calcula a quantidade de VIDAS que serão espalhados pelo labirinto
    qRelogios = 10 / Jogo->nivel + (rand() % (5 - Jogo->dificuldade)) * 2;
    qRelogios = fmax(3 - Jogo->dificuldade, qVidas);
    if (qRelogios < 0 || Jogo->dificuldade == 4) qVidas = 1;

    // Calcula a quantidade de professores
    qProfessores = fmin((int)(qCreditos * (Jogo->dificuldade / 5.0) + 4),
                        MAX_PROFESSORES_POR_LAB);
    qCreditos -= qProfessores;


    for (i = 0; i < qCreditos; i++)
        preencherVazioAleatorioCom(Jogo->labirintos[Jogo->labirintoAtual], 'C');

    popularProfessores(Jogo, qProfessores);

    for (i = 0; i < qRelogios; i++)
        preencherVazioAleatorioCom(Jogo->labirintos[Jogo->labirintoAtual], 'R');

    for (i = 0; i < qVidas; i++)
        preencherVazioAleatorioCom(Jogo->labirintos[Jogo->labirintoAtual], 'V');
}

void preencherVazioAleatorioCom(char lab[TAM_LAB][TAM_LAB], char preencher) {
    int i, j;   


    do {
        i = rand() % TAM_LAB;
        j = rand() % TAM_LAB;
                    TraceLog(LOG_INFO, "%c", lab[i][j]);

    } while (lab[i][j] != ' ');

    lab[i][j] = preencher;

}

void popularProfessores(Game *Jogo, int qtde) {
    int i, j;

    Jogo->qtdeProfessores = qtde;

    for (qtde; qtde >= 0; qtde--) {
        do {
            i = rand() % TAM_LAB;
            j = rand() % TAM_LAB;
        } while (Jogo->labirintos[Jogo->labirintoAtual][i][j] != ' ');

        Jogo->professores[qtde] = (Professor){(Vector2){i, j},
                                              (Vector2){
                                                  rand() % 1 == 0 ? 1 : -1,
                                              },
                                              1};
    }
}

void desenharLabirinto(Game *Jogo) {
    int x, y;
    Vector2 p;
    BeginMode2D(Jogo->camera);

    for (x = 0; x < TAM_LAB; x++) {
        for (y = 0; y < TAM_LAB; y++) {
            p = (Vector2){x * BLOCK_SIZE, y * BLOCK_SIZE};

            // Sempre desenha uma textura "livre" por baixo
            DrawTextureAutoScale(Jogo->texturas.livre, p, 0, BLOCK_SIZE, WHITE);

            switch (Jogo->labirintos[Jogo->labirintoAtual][y][x]) {
                case '#':
                    DrawTextureAutoScale(Jogo->texturas.parede, p, 0,
                                         BLOCK_SIZE, WHITE);
                    break;
                case 'R':
                    DrawTextureAutoScale(Jogo->texturas.relogio, p, 0,
                                         BLOCK_SIZE, WHITE);
                    break;
                case 'C':
                    DrawTextureAutoScale(Jogo->texturas.credito, p, 0,
                                         BLOCK_SIZE, WHITE);
                    break;
                case 'V':
                    DrawTextureAutoScale(Jogo->texturas.vida, p, 0, BLOCK_SIZE,
                                         WHITE);
                    break;
                case 'S':
                    DrawTextureAutoScale(Jogo->texturas.saida, p, 0, BLOCK_SIZE,
                                         WHITE);
                    break;
                case 'I':
                    DrawTextureAutoScale(Jogo->texturas.colega, p, 0,
                                         BLOCK_SIZE, WHITE);
                    break;
            }
        }
    }

    p = vectorMult(Jogo->Jogador.pos, BLOCK_VECTOR);

    DrawTextureAutoScale(Jogo->texturas.jogador, p, 0, BLOCK_SIZE, WHITE);

    desenharProfessores(Jogo);

    EndMode2D();
}

void desenharProfessores(Game *Jogo) {
    int i;

    for (i = 0; i < Jogo->qtdeProfessores; i++) {
        if (Jogo->professores[i].ativo)
            DrawTextureAutoScale(
                Jogo->texturas.professor,
                vectorMult(Jogo->professores[i].pos, BLOCK_VECTOR), 0,
                BLOCK_SIZE, WHITE);
    }
}

void atualizarProfessores(Game *Jogo) {
    int i, k;
    Vector2 destinoPos, novaDirecao;

    if (rand() % TAXA_ATUALIZACAO_PROFESSOR == 0) {
        for (i = 0; i < Jogo->qtdeProfessores; i++) {
            // Se o professor está inativo, não faz nada
            if (Jogo->professores[i].ativo) {
                // Muda a direção do professor, se possível
                irEmDirecaoAoJogador(&Jogo->professores[i], &Jogo->Jogador,
                                     Jogo->labirintos[Jogo->labirintoAtual]);

                destinoPos = vectorAdd(Jogo->professores[i].pos,
                                       Jogo->professores[i].dpos);

                // Se o desitno for uma parede
                if (Jogo->labirintos[Jogo->labirintoAtual][(int)destinoPos.y]
                                    [(int)destinoPos.x] == '#') {
                    k = 0;  // Numero de tentativas
                    do {
                        switch (rand() % 4) {
                            case 0:
                                novaDirecao = (Vector2){-1, 0};
                                break;
                            case 1:
                                novaDirecao = (Vector2){1, 0};
                                break;
                            case 2:
                                novaDirecao = (Vector2){0, 1};
                                break;
                            case 3:
                                novaDirecao = (Vector2){0, -1};
                                break;
                        }
                        k++;
                    } while (
                        Jogo->labirintos[Jogo->labirintoAtual][(
                            int)(Jogo->professores[i].pos.y + novaDirecao.y)][(
                            int)(Jogo->professores[i].pos.x + novaDirecao.x)] ==
                            '#' &&
                        k < 10);

                    // Atualiza a direção do professor
                    Jogo->professores[i].dpos = novaDirecao;

                } else {
                    // Atualiza a posição do professor
                    Jogo->professores[i].pos = destinoPos;

                    // Se o professor encontrou o jogador
                    if (abs(Jogo->Jogador.pos.x - Jogo->professores[i].pos.x) <=
                            1 &&
                        abs(Jogo->Jogador.pos.y - Jogo->professores[i].pos.y) <=
                            1) {
                        Jogo->professores[i].ativo = 0;
                        mudarCena(Jogo, CENA_PERGUNTA);
                    }
                }
            }
        }
    }
}

void atualizarPontuacao(Player *j) {
    //
}

void encerrarJogo(Game *Jogo) { descarregarRecursos(&Jogo); }

// Desenha o texto centralizado na coordenada X
void DrawTextCenter(char texto[], int x, int y, int size, Color cor) {
    int dx = MeasureText(texto, size) / 2;

    DrawText(texto, x - dx, y, size, cor);
}

// Desenha o texto limitado a um retangulo, devolve ultima posição desenhada
Vector2 DrawTextRec(char texto[], Rectangle box, int fontSize,
                    Color textColor) {
    char *palavras[MAX_PERGUNTA], *palavra;
    int qtdePalavras, i, dx;
    Vector2 referencia = {box.x, box.y};

    qtdePalavras = 0;
    palavra = strtok(texto, " ");

    while (palavra != NULL) {
        palavras[qtdePalavras] = palavra;
        qtdePalavras++;

        palavra = strtok(NULL, " ");
    }

    for (i = 0; i < qtdePalavras; i++) {
        dx = MeasureText(palavras[i], fontSize);

        if ((referencia.x + dx) > (box.x + box.width)) {
            referencia.x = box.x;
            referencia.y += fontSize;
        }

        DrawText(palavras[i], referencia.x, referencia.y, fontSize, textColor);

        referencia.x += dx + MeasureText(" ", fontSize);
    }

    return referencia;
}

// Desenha uma lista de texto em um retangulo
Vector2 DrawTextRecList(char texto[][MAX_OPTLEN], int lines, Rectangle box,
                        int fontSize, Color textColorActive,
                        Color textColorInactive, int selected) {
    int i;
    Rectangle referencia = box;
    Vector2 ultimo = {0, 0};

    for (i = 0; i < lines; i++) {
        ultimo =
            DrawTextRec(texto[i], referencia, fontSize,
                        selected == i ? textColorActive : textColorInactive);
        referencia.y = ultimo.y + (fontSize * 1.1);
    }
}

// Desenha uma lista de texto centralizado nas coorendas x e y
void DrawTextCenterList(char texto[][MAX_OPTLEN], int lines, int x, int y,
                        int fontSize, Color textColorActive,
                        Color textColorInactive, int selected) {
    int i, dy;

    for (i = 0; i < lines; i++) {
        dy = ((lines / 2.0) - i) * fontSize;
        DrawTextCenter(texto[i], x, y - dy, fontSize,
                       selected == i ? textColorActive : textColorInactive);
    }
}

// Desnhar minimapa
void desenharMiniMapa(char lab[TAM_LAB][TAM_LAB], Vector2 posJogador, int posX,
                      int posY, int size) {
    float tamCelula = (float)size / TAM_LAB;

    int x, y, q;

    DrawRectangle(posX, posY, size, size, GRAY);

    for (x = 0; x < TAM_LAB; x++) {
        for (y = 0; y < TAM_LAB; y++) {
            switch (lab[y][x]) {
                case '#':
                    DrawRectangle(x * tamCelula + posX, y * tamCelula + posY,
                                  ceil(tamCelula), ceil(tamCelula), BLACK);
                    break;
                case 'V':
                    DrawRectangle(x * tamCelula + posX, y * tamCelula + posY,
                                  ceil(tamCelula), ceil(tamCelula), RED);
                    break;

                case 'C':
                    DrawRectangle(x * tamCelula + posX, y * tamCelula + posY,
                                  ceil(tamCelula), ceil(tamCelula), C_YELLOW);
                    break;
                case 'R':
                    DrawRectangle(x * tamCelula + posX, y * tamCelula + posY,
                                  ceil(tamCelula), ceil(tamCelula), BLUE);
                    break;
            }
        }
    }

    // Esconde os quadrantes em que o jogador não está
    q = obterQuadrante(posJogador, TAM_LAB, TAM_LAB);
    if (q != 1)
        DrawRectangle(posX + size / 2, posY, size / 2, size / 2,
                      (Color){0, 0, 0, 165});
    if (q != 2)
        DrawRectangle(posX, posY, size / 2, size / 2, (Color){0, 0, 0, 165});
    if (q != 3)
        DrawRectangle(posX, posY + size / 2, size / 2, size / 2,
                      (Color){0, 0, 0, 165});
    if (q != 4)
        DrawRectangle(posX + size / 2, posY + size / 2, size / 2, size / 2,
                      (Color){0, 0, 0, 165});

    // Desenha o a representação do jogador
    DrawRectangle((posJogador.x - 2) * tamCelula + posX,
                  (posJogador.y - 2) * tamCelula + posY, tamCelula * 4,
                  tamCelula * 4, GREEN);
}

void carregarRecursos(Game *Jogo) {
    carregarTexturas(&(Jogo->texturas));
    carregarSons(&(Jogo->sons));
    carregarPerguntas(&(Jogo->perguntas), &(Jogo->qtdePerguntas));
    Jogo->perguntaAtual = rand() % Jogo->qtdePerguntas;

    carregarLabirintos(Jogo);
}

void descarregarRecursos(Game *Jogo) {
    TexturesList *tl = &Jogo->texturas;
    SoundList *sl = &Jogo->sons;
    Texture2D *t;
    Sound *s;
    int i;

    // Quantidade de elementos de cada lista, baseado nos tamanhos
    int qtdeT = sizeof(TexturesList) / sizeof(Texture2D);
    int qtdeS = sizeof(SoundList) / sizeof(Sound);

    for (i = 0; i < qtdeT; i++) {
        t = ((Texture2D *)tl) + i;  // Ponteiro para o elemento i da lista
        UnloadTexture(*t);
    }

    for (i = 0; i < qtdeS; i++) {
        s = ((Sound *)sl) + i;  // Ponteiro para o elemento i da lista
        UnloadSound(*s);
    }

    free(Jogo->perguntas);
}

void carregarTexturas(TexturesList *texturas) {
    carregaTextura(&(texturas->aluno), "./resources/aluno.png");
    carregaTextura(&(texturas->colega), "./resources/colega.png");
    carregaTextura(&(texturas->credito), "./resources/credito.png");
    carregaTextura(&(texturas->livre), "./resources/livre.png");
    carregaTextura(&(texturas->menu_creditos), "./resources/menu_creditos.png");
    carregaTextura(&(texturas->menu_tempo), "./resources/menu_tempo.png");
    carregaTextura(&(texturas->menu_vidas), "./resources/menu_vidas.png");
    carregaTextura(&(texturas->parede), "./resources/parede.png");
    carregaTextura(&(texturas->professor), "./resources/professor.png");
    carregaTextura(&(texturas->relogio), "./resources/relogio.png");
    carregaTextura(&(texturas->saida), "./resources/saida.png");
    carregaTextura(&(texturas->vida), "./resources/vida.png");
    carregaTextura(&(texturas->jogador), "./resources/jogador.png");
}

void carregarSons(SoundList *sons) {
    sons->select = LoadSound("resources/select.wav");
    sons->pickup = LoadSound("resources/pickup.wav");
    sons->hit = LoadSound("resources/hit.wav");
    sons->powerup = LoadSound("resources/powerup.wav");
    sons->select_m = LoadSound("resources/select_m.wav");
    sons->blocked = LoadSound("resources/blocked.wav");
    sons->plusTime = sons->powerup;
}

void carregaTextura(Texture2D *dest, char *file_name) {
    Image image =
        LoadImage(file_name);  // Load image data into CPU memory (RAM)
    *dest = LoadTextureFromImage(
        image);  // Image converted to texture, GPU memory (RAM -> VRAM)
    UnloadImage(image);
}

void carregarLabirintos(Game *Jogo) {
    FILE *arquivo;
    int i;

    // Abre o arquivo
    arquivo = fopen("./data/mazes.bin", "rb");

    // Se o arquivo for inválido
    if (arquivo == NULL) {
        perror("Erro ao abrir o arquivo");
        strcpy(Jogo->mensagem, "Erro ao abrir o arquivo do labirinto");
        mudarCena(Jogo, -1);
    } else {
        fread(&Jogo->qtdeLabirintos, sizeof(int), 1, arquivo);
        fread(&Jogo->labirintos, sizeof(Jogo->labirintos), 1, arquivo);


        for(int i = 0; i < 100; i++)
            TraceLog(LOG_INFO, "%s", Jogo->labirintos[0][i]);
    }
    // Fechar o arquivo
    fclose(arquivo);
}

void carregarPerguntas(Question **lista_p, int *qtde_perguntas) {
    // by: adsouza

    FILE *q_file;
    int q = 0, i;
    char pergunta_[MAX_PERGUNTA];
    Question *lista;

    // Abre o arquivo
    q_file = fopen("./data/questions.txt", "r");
    if (q_file == NULL) perror("Error opening file");

    // Enquanto conseguir ler uma linha
    while ((fgets(pergunta_, MAX_PERGUNTA, q_file)) != NULL) {
        // Alocação dinâmico de memória
        if (*lista_p == NULL)
            *lista_p = (Question *)calloc(1, sizeof(Question));
        else
            *lista_p =
                (Question *)realloc(*lista_p, (q + 1) * sizeof(Question));

        // Atualiza o apontador local
        lista = *lista_p;

        strcpy(lista[q].pergunta, pergunta_);
        lista[q].ja_respondida = 0;

        // Lê e armazena a qtde de opcoes e a respotas correta
        fscanf(q_file, "%d\n%d\n", &lista[q].n_alternativas,
               &lista[q].respostas_correta);

        // Itera, le e aramzena as alternativas
        for (i = 0; i < lista[q].n_alternativas; i++) {
            fgets(lista[q].alternativas[i], MAX_OPTLEN, q_file);
        }

        q++;
    }

    *qtde_perguntas = q;

    // Fechar o arquivo
    fclose(q_file);
}

void menuPrincipal(Game *Jogo) {
    // Navegar entre as opções
    alterarItemSelecionado(&Jogo->itemSelecionado, 4);

    // Se prescionar enter ou espaço, altre o menu
    if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
        switch (Jogo->itemSelecionado) {
            case 0:
                strcpy(Jogo->Jogador.nome, "\0");
                mudarCena(Jogo, CENA_MENU_NOVOJOGO1);
                break;
            case 1:
                mudarCena(Jogo, CENA_MENU_CARREGAR);
                break;
            case 2:
                mudarCena(Jogo, CENA_MENU_SOBRE);
                break;
            case 3:
                mudarCena(Jogo, -1);
                break;
        }
    }

    // Desenhar o menu
    ClearBackground(BLACK);
    DrawTextCenter("Os labirintos do INF", GetScreenWidth() / 2,
                   GetScreenHeight() / 3, 60, WHITE);

    // Desenha as opções
    char t[4][MAX_OPTLEN] = {"Inciar novo jogo", "Carregar um jogo", "Sobre",
                             "Sair"};
    DrawTextRecList(
        t, 4,
        (Rectangle){100, GetScreenHeight() - 210, GetScreenWidth() - 100, 0},
        45, RED, WHITE, Jogo->itemSelecionado);
}

void menuNovoJogo(Game *Jogo) {
    char blink;
    int key, len;

    if (Jogo->cenaAtual == CENA_MENU_NOVOJOGO1) {
        // Se for apertado ESC, volta para o menu principal
        if (IsKeyPressed(KEY_ESCAPE)) mudarCena(Jogo, CENA_MENU_PRINCIPAL);

        len = strlen(Jogo->Jogador.nome);

        // Se o jogador aperar enter

        if (IsKeyPressed(KEY_ENTER) && len > 0) {
            mudarCena(Jogo, CENA_MENU_NOVOJOGO2);

        } else {  // Caso contrário
            // Lê o nome do jogador
            key = GetCharPressed();

            // Se o caracter prescionado for válido e o nome não tiver atingido
            // o máximo
            if ((key >= 32) && (key <= 125) && (len < MAX_NOME_JOGADOR)) {
                Jogo->Jogador.nome[len] = (char)key;
                Jogo->Jogador.nome[len + 1] = '\0';
                PlaySound(Jogo->sons.select_m);
            }

            // Se for apertado pra apagar
            if (IsKeyPressed(KEY_BACKSPACE)) {
                if (len > 0) Jogo->Jogador.nome[len - 1] = '\0';
                PlaySound(Jogo->sons.select_m);
            }

            //"_" piscando
            blink =
                (int)GetTime() % 2 == 0 && len < MAX_NOME_JOGADOR ? '_' : ' ';

            ClearBackground(BLACK);

            DrawTextCenter("Os labirintos do INF", GetScreenWidth() / 2,
                           GetScreenHeight() / 5, 60, WHITE);
            DrawTextCenter("Novo jogo", GetScreenWidth() / 2,
                           GetScreenHeight() / 5 + 70, 30, GRAY);
            DrawTextCenter("Qual seu nome?", GetScreenWidth() / 2,
                           GetScreenHeight() / 2 - 50, 25, WHITE);
            DrawTextCenter(TextFormat("%s%c", Jogo->Jogador.nome, blink),
                           GetScreenWidth() / 2, GetScreenHeight() / 2, 40,
                           WHITE);

            DrawTextCenter("<prescione enter para confirmar>",
                           GetScreenWidth() / 2, GetScreenHeight() - 50, 20,
                           GRAY);
        }
    } else {
        if (IsKeyPressed(KEY_ENTER)) {
            // Inicia o jogo

            Jogo->dificuldade = Jogo->itemSelecionado + 1;
            Jogo->nivel = 1;
            Jogo->Jogador.vidas = (5 - Jogo->dificuldade) * 2;

            iniciarLabirinto(Jogo);
        }

        if (IsKeyPressed(KEY_ESCAPE)) mudarCena(Jogo, CENA_MENU_NOVOJOGO1);

        alterarItemSelecionado(&Jogo->itemSelecionado, 4);

        ClearBackground(BLACK);

        DrawTextCenter("Os labirintos do INF", GetScreenWidth() / 2,
                       GetScreenHeight() / 5, 60, WHITE);
        DrawTextCenter("Novo jogo", GetScreenWidth() / 2,
                       GetScreenHeight() / 5 + 70, 30, GRAY);
        DrawTextCenter("Selecionar dificuldade", GetScreenWidth() / 2,
                       GetScreenHeight() / 2 - 50, 25, WHITE);

        char opt[4][MAX_OPTLEN] = {"Fácil", "Médio", "Difícl", "Impossível"};

        DrawTextCenterList(opt, 4, GetScreenWidth() / 2, GetScreenHeight() / 2,
                           40, RED, WHITE, Jogo->itemSelecionado);

        DrawTextCenter("<prescione enter para confirmar>", GetScreenWidth() / 2,
                       GetScreenHeight() - 50, 20, GRAY);
    }
}

void menuPause(Game *Jogo) {
    int opcoesMenu, font_size, dx;
    opcoesMenu = 3;
    font_size = 30;
    dx = font_size + 5;

    // Volta ao jogo
    if (IsKeyPressed(KEY_ESCAPE)) mudarCena(Jogo, CENA_LABIRINTO);

    // Navegar entre as opções
    alterarItemSelecionado(&Jogo->itemSelecionado, opcoesMenu);

    // Se prescionar enter ou espaço, altre o menu
    if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
        switch (Jogo->itemSelecionado) {
            case 0:
                mudarCena(Jogo, CENA_MENU_SALVAR);
                break;
            case 1:
                mudarCena(Jogo, CENA_MENU_PRINCIPAL);
                break;
            case 2:
                mudarCena(Jogo, -1);
                break;
        }
    }

    // Desenhar o menu
    DrawRectangle(BLOCK_SIZE * 4, BLOCK_SIZE * 4, BLOCK_SIZE * 42,
                  BLOCK_SIZE * 42, DARKGRAY);
    DrawRectangle(BLOCK_SIZE * 5, BLOCK_SIZE * 5, BLOCK_SIZE * 40,
                  BLOCK_SIZE * 40, BLACK);

    DrawTextCenter("[jogo pausado]", BLOCK_SIZE * 25, GetScreenHeight() / 4,
                   (int)(font_size * 1.5), GRAY);

    // Desenha as opções;
    DrawTextCenterList(
        (char[3][MAX_OPTLEN]){"Salvar jogo", "Menu principal", "Sair do jogo"},
        3, BLOCK_SIZE * 25, GetScreenHeight() / 2, font_size, RED, WHITE,
        Jogo->itemSelecionado);

    DrawTextCenter("<prescione ESC para voltar ao jogo>", BLOCK_SIZE * 25,
                   BLOCK_SIZE * 40, (int)(font_size * 0.5), GRAY);
}

void cenaPergunta(Game *Jogo) {
    int font_size, dx, i;
    Rectangle boxTexto;
    Vector2 ultimoDesenho = {0, 0};

    font_size = 30;
    dx = font_size + 5;

    // Escolhe uma pergunta aleatório
    i = 0;
    while (Jogo->perguntas[Jogo->perguntaAtual].ja_respondida == 1 &&
           i < Jogo->qtdePerguntas) {
        Jogo->perguntaAtual = rand() % Jogo->qtdePerguntas;

        i++;
    }

    if (i == Jogo->qtdePerguntas)
        Jogo->perguntas[Jogo->perguntaAtual].ja_respondida = 0;

    Question p = Jogo->perguntas[Jogo->perguntaAtual];

    // Navegar entre as opções
    alterarItemSelecionado(&Jogo->itemSelecionado, p.n_alternativas);

    // Ao prescionar enter
    if (IsKeyPressed(KEY_ENTER)) {
        Jogo->perguntas[Jogo->perguntaAtual].ja_respondida = 1;

        // Se a resposta está correta
        if (Jogo->perguntas[Jogo->perguntaAtual].respostas_correta ==
            (Jogo->itemSelecionado + 1)) {
            // Spawana um credito

            PlaySound(Jogo->sons.powerup);
            Jogo->Jogador.creditosMapa++;
            Jogo->Jogador.creditosTotal++;
        } else {
            // Perde uma vida
            mudarCena(Jogo, CENAESPECIAL_PERDEUVIDA);
            PlaySound(Jogo->sons.hit);
        }

        // Volta para a cena do jogo
        mudarCena(Jogo, CENA_LABIRINTO);
    }

    // Desenhar o menu
    DrawRectangle(BLOCK_SIZE * 4, BLOCK_SIZE * 4, BLOCK_SIZE * 42,
                  BLOCK_SIZE * 42, DARKGRAY);
    DrawRectangle(BLOCK_SIZE * 5, BLOCK_SIZE * 5, BLOCK_SIZE * 40,
                  BLOCK_SIZE * 40, BLACK);

    // Escreve a pergunta na tela
    boxTexto = (Rectangle){BLOCK_SIZE * 6, BLOCK_SIZE * 6, BLOCK_SIZE * 38, 0};
    ultimoDesenho =
        DrawTextRec(TextFormat("%s", p.pergunta), boxTexto, font_size, GRAY);

    // Escreve as opções
    boxTexto = (Rectangle){BLOCK_SIZE * 6, ultimoDesenho.y + font_size * 2,
                           BLOCK_SIZE * 38};

    DrawTextRecList(p.alternativas, p.n_alternativas, boxTexto, font_size, RED,
                    WHITE, Jogo->itemSelecionado);
}

// Muda a cena atual
void mudarCena(Game *Jogo, int cena) {
    Jogo->cenaAtual = cena;
    Jogo->itemSelecionado = 0;
    PlaySound(Jogo->sons.select);
}

void menuCarregarJogo(Game *Jogo) {
    if (IsKeyPressed(KEY_ESCAPE)) mudarCena(Jogo, CENA_MENU_PRINCIPAL);

    ClearBackground(YELLOW);
}

// Desenha o menu sobre, com informações sobre o jogo e desenvolvedores
void menuSobre(Game *Jogo) {
    if (IsKeyPressed(KEY_ESCAPE)) {
        mudarCena(Jogo, CENA_MENU_PRINCIPAL);
    }
    ClearBackground(BLACK);

    DrawTextRec("aa",
                (Rectangle){BLOCK_SIZE * 3, BLOCK_SIZE * 3,
                            GetScreenWidth() - BLOCK_SIZE * 3},
                20, WHITE);

    DrawTextCenter("<prescione ESC para voltar ao menu principal>",
                   GetScreenWidth() / 2, GetScreenHeight() - 30, 15, GRAY);
}

// Desenha o menu de saida do jogo
void menuEspecialSaindo(char mensagem[]) {
    BeginDrawing();

    ClearBackground(BLACK);
    DrawTextCenter("Os labirintos do INF", GetScreenWidth() / 2,
                   GetScreenHeight() / 5, 60, WHITE);
    DrawTextCenter("Saindo do jogo...", GetScreenWidth() / 2,
                   GetScreenHeight() / 5 + 70, 30, GRAY);
    DrawTextCenter("Obrigado por jogar :)", GetScreenWidth() / 2,
                   GetScreenHeight() / 2, 40, WHITE);

    DrawTextCenter(mensagem, GetScreenWidth() / 2, GetScreenHeight() - 50, 20,
                   GRAY);

    EndDrawing();
}

// Verifica se foi prescionado uma tecla para mudar o item selecionado e então
// muda
void alterarItemSelecionado(int *itemSelecionado, int qtdeItems) {
    if (IsKeyPressed(KEY_UP) && (*itemSelecionado) > 0) (*itemSelecionado)--;
    if (IsKeyPressed(KEY_DOWN) && (*itemSelecionado) < (qtdeItems - 1))
        (*itemSelecionado)++;
}

// Inicializa um novo labirinto
void iniciarLabirinto(Game *Jogo) {
    Jogo->labirintoAtual = 0;  /// Jogo->nivel - 1 % Jogo->qtdeLabirintos;

    TraceLog(LOG_INFO, "Iniciando labirinto %s", Jogo->labirintos[Jogo->labirintoAtual][0]);

    popularLabirinto(Jogo);
    TraceLog(LOG_INFO, "DEBUG1");

    // Inica o jogador
    Jogo->Jogador.pos =
        obterInicioLabirinto(Jogo->labirintos[Jogo->labirintoAtual]);
    Jogo->Jogador.creditosMapa = 0;
    Jogo->Jogador.tempoMapa = 0;
    Jogo->tempoMaximo = 600;

    mudarCena(Jogo, CENA_LABIRINTO);
}

Vector2 vectorAdd(Vector2 v1, Vector2 v2) {
    Vector2 v3 = {v1.x + v2.x, v1.y + v2.y};
    return v3;
}

Vector2 vectorSub(Vector2 v1, Vector2 v2) {
    return (Vector2){v1.x - v2.x, v1.y - v2.y};
}

Vector2 vectorMult(Vector2 v1, Vector2 v2) {
    return (Vector2){v1.x * v2.x, v1.y * v2.y};
}

// Desenha uma textura com a largunra maxima informada
void DrawTextureAutoScale(Texture2D texture, Vector2 position, float rotation,
                          float maxWidth, Color tint) {
    Rectangle source = {0.0f, 0.0f, (float)texture.width,
                        (float)texture.height};
    Rectangle dest = {position.x, position.y, (float)maxWidth,
                      (float)texture.height * maxWidth / texture.width};
    Vector2 origin = {0.0f,
                      (texture.height * maxWidth / texture.width) - maxWidth};

    DrawTexturePro(texture, source, dest, origin, rotation, tint);
}

// Obtem o quadrante de um ponto em relação a um retangulo
int obterQuadrante(Vector2 p, int width, int height) {
    int r = -1;
    if (p.x >= width / 2) {
        if (p.y >= height / 2)
            r = 4;
        else
            r = 1;
    } else {
        if (p.y >= height / 2)
            r = 3;
        else
            r = 2;
    }
    return r;
}

// Cena especial: perdeu vida
void cenaEspecialPerdeuVida(Game *Jogo) {
    Jogo->Jogador.vidas--;
    PlaySound(Jogo->sons.hit);
    mudarCena(Jogo, CENA_LABIRINTO);
}

// Movimenta o jogador no mapa
void atualizarJogador(Game *Jogo) {
    Vector2 dpos = {0.0, 0.0}, proximaPos;

    Jogo->Jogador.tempoMapa += GetFrameTime();

    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) dpos.y = -1.0;
    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) dpos.y = +1.0;
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) dpos.x = -1.0;
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) dpos.x = +1.0;

    proximaPos = vectorAdd(Jogo->Jogador.pos, dpos);

    if (Jogo->labirintos[Jogo->labirintoAtual][(int)proximaPos.y]
                        [(int)proximaPos.x] != '#') {
        Jogo->Jogador.pos = proximaPos;

        switch (Jogo->labirintos[Jogo->labirintoAtual][(int)proximaPos.y]
                                [(int)proximaPos.x]) {
            case 'C':
                PlaySound(Jogo->sons.powerup);
                Jogo->Jogador.creditosMapa++;
                Jogo->Jogador.creditosTotal++;
                Jogo->labirintos[Jogo->labirintoAtual][(int)proximaPos.y]
                                [(int)proximaPos.x] = ' ';
                break;
            case 'S':
                if (Jogo->Jogador.creditosMapa >= Jogo->creditosNecessarios)
                    iniciarLabirinto(Jogo);
                // mudarCena(Jogo, CENA_LABIRINTO);
                else {
                    PlaySound(Jogo->sons.blocked);
                }
            case 'R':
                Jogo->tempoMaximo += 30;
                PlaySound(Jogo->sons.plusTime);
                Jogo->labirintos[Jogo->labirintoAtual][(int)proximaPos.y]
                                [(int)proximaPos.x] = ' ';
        }
    }
};

// Verifica se o professor possui linha de visão com o jogador, sem parades no
// meio, limitado vertical e horiziontalmente
int irEmDirecaoAoJogador(Professor *p, Player *a, char lab[TAM_LAB][TAM_LAB]) {
    int i, possuiVisao = 1;
    Vector2 dpos = {0.0, 0.0};
    Vector2 cpos = p->pos;

    if (p->pos.x == a->pos.x)
        dpos.y = p->pos.y - a->pos.y > 0 ? -1 : 1;
    else if (p->pos.y == a->pos.y)
        dpos.x = p->pos.x - a->pos.y > 0 ? -1 : 1;

    if (dpos.x != 0 || dpos.y != 0) {
        while (possuiVisao && (cpos.x != a->pos.x || cpos.y != a->pos.y)) {
            cpos = vectorAdd(cpos, dpos);
            if (lab[(int)cpos.y][(int)cpos.x] == '#') possuiVisao = 0;
        }
    } else
        possuiVisao = 0;

    if (possuiVisao) p->dpos = dpos;

    return possuiVisao;
}

Vector2 obterInicioLabirinto(char lab[TAM_LAB][TAM_LAB]) {
    int i, j;
    while (lab[i][j] != 'I' && (i < TAM_LAB && j < TAM_LAB)) {
        i++;
        j++;
    }

    return (Vector2){j, i};
}
