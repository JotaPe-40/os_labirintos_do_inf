#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAPA_TAM 100
#define QTD_MAPAS 100

void carregarMapa(char m[MAPA_TAM][MAPA_TAM], char *nome, int *qtdeMapas);

int main(int argc, char const *argv[]) {
    char mapas[QTD_MAPAS][MAPA_TAM][MAPA_TAM];
    int qtdeMapas = 0;

    for (int i = 0; i <= QTD_MAPAS - 1; i++) {
        char nome[2] = {(char)(i + '0')};
        carregarMapa(mapas[i], nome, &qtdeMapas);
    };

    FILE *dest = fopen("./data/mazes.bin", "wb");

    if (dest != NULL) {
        fwrite(&qtdeMapas, sizeof(int), 1, dest);
        fwrite(mapas, sizeof(mapas), 1, dest);
    }

    printf("Quantidade de mapas: %d\n", qtdeMapas);
    return 0;
}


void carregarMapa(char m[MAPA_TAM][MAPA_TAM], char *nome, int *qtdeMapas) {
    // by: adsouza

    FILE *arquivo;
    int i;

    char file[50] = "./data/mazes_txt/";
    strcat(file, nome);
    strcat(file, ".txt");

    // Abre o arquivo
    arquivo = fopen(file, "r");
    if (arquivo == NULL) {
        perror("Erro abrindo o arquivo");
    } else {
        for (i = 0; i < MAPA_TAM; i++) {
            if (fgets(m[*qtdeMapas], MAPA_TAM+2, arquivo) == NULL){
                perror("Erro carregando o mapa");
            }
                
        }
        *qtdeMapas += 1;
    }

    // Fechar o arquivo
    fclose(arquivo);
}
