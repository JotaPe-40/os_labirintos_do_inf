#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAPA_TAM 25


void carregarMapa(char m[MAPA_TAM][MAPA_TAM], char *nome);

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

    for (i = 0; i < MAPA_TAM + 1; i++) {
        if (fgets(m[i], MAPA_TAM+2, arquivo) == NULL)
            perror("Erro carregando o mapa");
    }

    // Fechar o arquivo
    fclose(arquivo);
}
