#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>

#define MAX 100

typedef struct {
    char titulo[100];
    char autor[100];
    int ano;

    int emprestado;
    char usuario[100];
    char dataEmprestimo[20];
    char dataDevolucao[20];
} Livro;


Livro biblioteca[MAX];
int totalLivros = 0;


void cadastrarLivro() {
    if (totalLivros >= MAX) {
        printf("Limite de livros atingido!\n");
        return;
    }

    printf("Título: ");
    fgets(biblioteca[totalLivros].titulo, 100, stdin);
    biblioteca[totalLivros].titulo[strcspn(biblioteca[totalLivros].titulo, "\n")] = 0;

    printf("Autor: ");
    fgets(biblioteca[totalLivros].autor, 100, stdin);
    biblioteca[totalLivros].autor[strcspn(biblioteca[totalLivros].autor, "\n")] = 0;

    printf("Ano: ");
    scanf("%d", &biblioteca[totalLivros].ano);
    getchar();

    biblioteca[totalLivros].emprestado = 0;
    strcpy(biblioteca[totalLivros].usuario, "-");
    strcpy(biblioteca[totalLivros].dataEmprestimo, "-");
    strcpy(biblioteca[totalLivros].dataDevolucao, "-");

    totalLivros++;

    printf("Livro cadastrado com sucesso!\n");
}


// ----------- ORDENAR COM BUBBLE SORT -----------
void ordenarLivros() {
    for (int i = 0; i < totalLivros - 1; i++) {
        for (int j = 0; j < totalLivros - i - 1; j++) {
            if (strcmp(biblioteca[j].titulo, biblioteca[j + 1].titulo) > 0) {
                Livro aux = biblioteca[j];
                biblioteca[j] = biblioteca[j + 1];
                biblioteca[j + 1] = aux;
            }
        }
    }
}


void emprestarLivro() {
    char titulo[100];
    printf("Título do livro: ");
    fgets(titulo, 100, stdin);
    titulo[strcspn(titulo, "\n")] = 0;

    for (int i = 0; i < totalLivros; i++) {

        if (strcmp(biblioteca[i].titulo, titulo) == 0) {

            if (biblioteca[i].emprestado == 1) {
                printf("Este livro já está emprestado.\n");
                return;
            }

            printf("Nome do usuário: ");
            fgets(biblioteca[i].usuario, 100, stdin);
            biblioteca[i].usuario[strcspn(biblioteca[i].usuario, "\n")] = 0;

            printf("Data do empréstimo: ");
            fgets(biblioteca[i].dataEmprestimo, 20, stdin);
            biblioteca[i].dataEmprestimo[strcspn(biblioteca[i].dataEmprestimo, "\n")] = 0;

            biblioteca[i].emprestado = 1;

            printf("Empréstimo realizado com sucesso!\n");
            return;
        }
    }

    printf("Livro não encontrado.\n");
}


void devolverLivro() {
    char titulo[100];
    printf("Título do livro: ");
    fgets(titulo, 100, stdin);
    titulo[strcspn(titulo, "\n")] = 0;

    for (int i = 0; i < totalLivros; i++) {
        if (strcmp(biblioteca[i].titulo, titulo) == 0) {

            if (biblioteca[i].emprestado == 0) {
                printf("Este livro não está emprestado.\n");
                return;
            }

            printf("Data da devolução: ");
            fgets(biblioteca[i].dataDevolucao, 20, stdin);
            biblioteca[i].dataDevolucao[strcspn(biblioteca[i].dataDevolucao, "\n")] = 0;

            biblioteca[i].emprestado = 0;

            printf("Livro devolvido com sucesso!\n");
            return;
        }
    }

    printf("Livro não encontrado.\n");
}

void listarLivros() {
    printf("\n=== LIVROS CADASTRADOS ===\n");
    for (int i = 0; i < totalLivros; i++) {
        printf("\nTítulo: %s\nAutor: %s\nAno: %d\nStatus: %s",
            biblioteca[i].titulo,
            biblioteca[i].autor,
            biblioteca[i].ano,
            biblioteca[i].emprestado ? "Emprestado" : "Disponível"
        );

        if (biblioteca[i].emprestado) {
            printf("\nUsuário: %s\nData Empréstimo: %s\n",
                biblioteca[i].usuario,
                biblioteca[i].dataEmprestimo
            );
        } else if (strcmp(biblioteca[i].dataDevolucao, "-") != 0) {
            printf("\nÚltima devolução: %s\n", biblioteca[i].dataDevolucao);
        }
    }
}
// ---------- MAIN -----------
int main() {
    setlocale(LC_ALL, "pt_BR.UTF-8");

    int op;

    do {
        printf("\n===== BIBLIOTECA =====\n");
        printf("1 - Cadastrar livro\n");
        printf("2 - Emprestar livro\n");
        printf("3 - Devolver livro\n");
        printf("4 - Listar livros\n");
        printf("0 - Sair\n");
        printf("Escolha: ");

        scanf("%d", &op);
        getchar();

        switch (op) {
            case 1: cadastrarLivro(); ordenarLivros(); break;
            case 2: emprestarLivro(); break;
            case 3: devolverLivro(); break;
            case 4: listarLivros(); break;
            case 0: printf("Sistema encerrado.\n"); break;
            default: printf("Opção inválida!\n");
        }

    } while (op != 0);

    return 0;
}
