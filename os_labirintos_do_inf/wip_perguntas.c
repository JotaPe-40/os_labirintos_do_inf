#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PERGUNTA 300
#define MAX_OPTS 6
#define MAX_OPTLEN 100

typedef struct Question {
    char pergunta[MAX_PERGUNTA];
    int n_alternativas;
    int respostas_correta;
    char alternativas[MAX_OPTS][MAX_OPTLEN];
    int ja_respondida;
} Question;

Question getRandomQuestion(Question *list, int qtde_perguntas) {
    int r, c = 0;
    do {
        r = rand() % qtde_perguntas;
        c++;
    } while (list[r].ja_respondida == 1 && c < qtde_perguntas);

    if (c == qtde_perguntas) r = 0;
    list[r].ja_respondida = 1;

    return list[r];
}

void getQuestions(Question *list, int *qtde_perguntas) {
    // by: adsouza

    FILE* q_file;
    int q_i = 0, i;

    // Abre o arquivo
    q_file = fopen("./data/questions.txt", "r");
    if (q_file == NULL) perror("Error opening file");

    // Enquanto conseguir ler uma linha
    while ((fgets(list[q_i].pergunta, MAX_PERGUNTA, q_file)) != NULL) {
        *qtde_perguntas += 1;

        list[q_i].ja_respondida = 0;

        // Lê e armazena a qtde de opcoes e a respotas correta
        fscanf(q_file, "%d\n%d\n", &list[q_i].n_alternativas,
               &list[q_i].respostas_correta);

        // DEBUG: printf("%s \n\t%d\n\t%d\n", list[q_i].pergunta,
        // list[q_i].n_alternativas, list[q_i].respostas_correta);

        // Itera, le e aramzena as alternativas
        for (i = 0; i < list[q_i].n_alternativas; i++) {
            fgets(list[q_i].alternativas[i], MAX_OPTLEN, q_file);

            // DEBUG: printf("\t\t(%d) %s", i, list[q_i].alternativas[i]);
        }

        q_i++;
    }

    // Fechar o arquivo
    fclose(q_file);
}

int main() {
    Question question_list[100];
    int qtde_perguntas = 0;
    srand(time(NULL));

    getQuestions(question_list, &qtde_perguntas);
    printf("%d perguntas coletadas\n", qtde_perguntas);

    // Imprime que questão aleatória
    Question r = getRandomQuestion(question_list, qtde_perguntas);
    
    printf("%s \n\t%d\n\t%d\n", r.pergunta,
           r.n_alternativas, r.respostas_correta);
    for (int i = 0; i < r.n_alternativas; i++) {
        printf("\t\t(%d) %s", i, r.alternativas[i]);
    }
    

    return 0;
}
