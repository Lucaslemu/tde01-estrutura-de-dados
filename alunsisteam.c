#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// a definição da struct Aluno, que representa um nó da lista
typedef struct Aluno {
    int matricula;          // o identificador único do aluno
    char nome[50];          // nome 
    struct Aluno *proximo;  // ponteiro para o próximo nó da lista
} Aluno;

// funcao para criar um novo aluno com os dados fornecidos
Aluno* criarAluno(int matricula, char nome[]) {
    Aluno *novo = (Aluno*) malloc(sizeof(Aluno)); // aloca memoria dinamicamente
    if (novo == NULL) {
        printf("Erro na alocação de memoria!\n");
        exit(1);
    }
    novo->matricula = matricula;
    strcpy(novo->nome, nome);
    novo->proximo = NULL; // Inicialmente, o próximo é NULL
    return novo;
}
    
// insere um novo aluno no inicio da lista
void inserirAluno(Aluno **lista, int matricula, char nome[]) {
    Aluno *novo = criarAluno(matricula, nome);
    novo->proximo = *lista; // O próximo do novo nó aponta para o primeiro nó atual
    *lista = novo;          // O início da lista passa a ser o novo nó
    printf("Aluno inserido com sucesso!\n");
}

// Remove um aluno da lista pela matricula
void removerAluno(Aluno **lista, int matricula) {
    Aluno *atual = *lista;
    Aluno *anterior = NULL;

    // Percorre a lista ate encontrar o aluno ou o fim da lista
    while (atual != NULL && atual->matricula != matricula) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) {
        printf("Aluno com matricula %d nao encontrado.\n", matricula);
        return;
    }

    // Se o aluno a remover é o primeiro da lista
    if (anterior == NULL) {
        *lista = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }

    free(atual); // Libera a memória do nó removido
    printf("Aluno removido com sucesso!\n");
}

// mostra todos os alunos da lista
void exibirAlunos(Aluno *lista) {
    if (lista == NULL) {
        printf("Lista vazia.\n");
        return;
    }
    printf("Lista de alunos:\n");
    Aluno *atual = lista;
    while (atual != NULL) {
        printf("Matricula: %d | Nome: %s\n", atual->matricula, atual->nome);
        atual = atual->proximo;
    }
}

// Funçao principal com menu para interação com o usuario
int main() { 

    Aluno *lista = NULL; // inicialmente, a lista esta vazia
    int opcao, matricula;
    char nome[50];

    do {
        printf("\n--- Sistema de Cadastro de Alunos ---\n");
        printf("1. Inserir aluno\n");
        printf("2. Remover aluno\n");
        printf("3. Exibir alunos\n");
        printf("4. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar(); // pra limpa o buffer do teclado

        switch (opcao) {
            case 1:
                printf("Digite a matricula: ");
                scanf("%d", &matricula);
                getchar();
                printf("Digite o nome: ");
                fgets(nome, sizeof(nome), stdin);
                nome[strcspn(nome, "\n")] = 0; // remove o '\n' do fgets
                inserirAluno(&lista, matricula, nome);
                break;
            case 2:
                printf("Digite a matricula do aluno a remover: ");
                scanf("%d", &matricula);
                removerAluno(&lista, matricula);
                break;
            case 3:
                exibirAlunos(lista);
                break;
            case 4:
                printf("Encerrando o programa.\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 4);

    // libera toda a memoria alocada antes de sair
    Aluno *temp;
    while (lista != NULL) {
        temp = lista;
        lista = lista->proximo;
        free(temp);
    }

    return 0;
}
