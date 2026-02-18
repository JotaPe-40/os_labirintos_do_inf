#ifndef MAIN_H
#define MAIN_H

void desenharJogoPrincipal(Game *);
void loopJogo(Game *);
void pupularMapa(Game *);
void preencherVazioAleatorioCom(char [MAPA_TAM][MAPA_TAM], char);
void popularProfessores(Game *, int);
void desenharMapa(Game *);
void desenharProfessores(Game *);
void atualizarProfessores(Game *);
void atualizarPontuacao(Player *);
void encerrarJogo(Game *);
void DrawTextCenter(char [], int, int, int, Color);
Vector2 DrawTextRec(char [], Rectangle, int, Color);
Vector2 DrawTextRecList(char **, int, Rectangle, int, Color, Color, int);
void DrawTextCenterList(char **, int, int, int, int, Color, Color, int);
void desenharMiniMapa(char [MAPA_TAM][MAPA_TAM], Vector2, int, int, int);
void carregarRecursos(Game *);
void descarregarRecursos(Game *);
void carregarTexturas(TexturesList *);
void carregarSons(SoundList *);
void carregaTextura(Texture2D *, char *);
void carregarMapa(Game *);
void carregarPerguntas(Question **, int *);
void menuPrincipal(Game *);
void menuNovoJogo(Game *);
void menuPause(Game *);
void menuPergunta(Game *);
void mudarCena(Game *, int);
void menuCarregarJogo(Game *);
void menuSobre(Game *);
void menuEspecialSaindo(char []);
void alterarItemSelecionado(int *, int);
void inicarLabirinto(Game *);
Vector2 vectorAdd(Vector2, Vector2);
Vector2 vectorSub(Vector2, Vector2);
Vector2 vectorMult(Vector2, Vector2);
void moveJogador(char [MAPA_TAM][MAPA_TAM], Player *);

#endif MAIN_H