#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <stdbool.h>
#include <string.h>


typedef int Tipo_Chave;

typedef struct{
    Tipo_Chave chave;
    char nome[50];
    char curso[50];
    float mensalidade;
}Registro;

typedef struct Aux_Elemento{
    Registro r;
    struct Aux_Elemento *proximo;
}Elemento;

typedef Elemento *PONT;

typedef struct{
    PONT inicio;
}Lista;



void Inicializar_Lista(Lista *L){
    L->inicio = NULL;
}

PONT Busca_Sequencial_Aux(Lista *L, Tipo_Chave ch, PONT *anterior){
    *anterior = NULL;
    PONT atual = L->inicio;

    while((atual != NULL) && (atual->r.chave != ch)){
        *anterior = atual;
        atual = atual->proximo;
    }

    if(atual != NULL)
        return atual;

    return NULL;
}

bool Inserir_Elemento_Lista(Lista *L, Registro r){
    PONT anterior, i;

    i = Busca_Sequencial_Aux(L, r.chave, &anterior);

    if(i != NULL){
        return false; 
    }

    i = (PONT) malloc(sizeof(Elemento));
    if(i == NULL){
        return false;
    }

    i->r = r;

    if(anterior == NULL){
        i->proximo = L->inicio;
        L->inicio = i;
    } else {
        i->proximo = anterior->proximo;
        anterior->proximo = i;
    }

    return true;
}

bool Excluir_Elemento_Lista(Lista *L, Tipo_Chave ch){
    PONT anterior, i;

    i = Busca_Sequencial_Aux(L, ch, &anterior);

    if(i == NULL){
        return false;
    }

    if(anterior == NULL){
        L->inicio = i->proximo;
    } else {
        anterior->proximo = i->proximo;
    }

    free(i);
    return true;
}

void Imprimir_Lista(Lista *L){
    PONT aux = L->inicio;

    if(aux == NULL){
        printf("Lista vazia!\n");
        return;
    }

    while(aux != NULL){
        printf("\nMatricula: %d", aux->r.chave);
        printf("\nNome: %s", aux->r.nome);
        printf("\nCurso: %s\n", aux->r.curso);
        printf("---------------------------");

        aux = aux->proximo;
    }
    printf("\nMensalidade: %.2f", aux->r.mensalidade);
    printf("\n");
}

void Buscar_Aluno(Lista *L, Tipo_Chave ch){
    PONT p = L->inicio;

    while(p != NULL){
        if(p->r.chave == ch){
            printf("\nAluno encontrado!\n");
            printf("Matricula: %d\n", p->r.chave);
            printf("Nome: %s\n", p->r.nome);
            printf("Curso: %s\n", p->r.curso);
            return;
        }
        p = p->proximo;
    }

    printf("Aluno nao encontrado!\n");
}

void Reinicializar_Lista(Lista *L){
    PONT aux = L->inicio;

    while(aux != NULL){
        PONT temp = aux;
        aux = aux->proximo;
        free(temp);
    }

    L->inicio = NULL;
}

void Contar_Alunos_Curso(Lista *L, char curso[]){
    PONT aux = L->inicio;
    int contador = 0;

    while(aux != NULL){
        if(strcmp(aux->r.curso, curso) == 0){
            contador++;
        }
        aux = aux->proximo;
    }

    printf("\nTotal de alunos no curso %s: %d\n", curso, contador);
}

void Calcular_Faturamento(Lista *L){
    PONT aux = L->inicio;
    float total = 0;

    while(aux != NULL){
        total += aux->r.mensalidade;
        aux = aux->proximo;
    }

    printf("\nFaturamento total mensal: R$ %.2f\n", total);
}

int main(){
    setlocale(LC_ALL, "");

    Lista L;
    Inicializar_Lista(&L);

    int opcao;
    char sair;
    Registro a;

    do{
        printf("\n===== MENU =====\n");
        printf("1 - Cadastrar aluno\n");
        printf("2 - Remover aluno\n");
        printf("3 - Buscar aluno\n");
        printf("4 - Listar alunos\n");
        printf("5 - Contar alunos por curso\n");
        printf("6 - Calcular faturamento mensal\n");
        printf("Digite a opcao: ");
        scanf("%d", &opcao);

        printf("\n========================\n");

        switch(opcao){

            case 1:
                printf("Matricula: ");
                scanf("%d", &a.chave);

                printf("Nome: ");
                scanf(" %[^\n]", a.nome);

                printf("Curso: ");
                scanf(" %[^\n]", a.curso);

                printf("Mensalidade: ");
                scanf("%f", &a.mensalidade);

                if(Inserir_Elemento_Lista(&L, a))
                    printf("Aluno cadastrado com sucesso!\n");
                else
                    printf("Erro: matricula ja existente!\n");
                break;

            case 2:
                printf("Digite a matricula para remover: ");
                scanf("%d", &a.chave);

                if(Excluir_Elemento_Lista(&L, a.chave))
                    printf("Aluno removido!\n");
                else
                    printf("Aluno nao encontrado!\n");
                break;

            case 3:
                printf("Digite a matricula para buscar: ");
                scanf("%d", &a.chave);
                Buscar_Aluno(&L, a.chave);
                break;

            case 4:
                Imprimir_Lista(&L);
                break;

            case 5:
                printf("Digite o nome do curso: ");
                scanf(" %[^\n]", a.curso);
                Contar_Alunos_Curso(&L, a.curso);
                break;

            case 6:
                Calcular_Faturamento(&L);
                break;

            default:
                printf("Opcao invalida!\n");
        }

        printf("\nDeseja sair? (s/n): ");
        scanf(" %c", &sair);

    }while(sair != 's');

    Reinicializar_Lista(&L);
    return 0;
}