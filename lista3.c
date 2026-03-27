#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <stdbool.h>

#define max 50
#define inv -1

typedef int Tipo_Chave;

typedef struct {
    Tipo_Chave chave;
} Registro;

typedef struct {
    Registro r;
    int proximo; 
} Elemento;

typedef struct {
    Elemento V[max];
    int inicio;
    int disponivel;
} Lista;

void Iniciar_Lista(Lista *L) {
    int i;
    for (i = 0; i < max - 1; i++)
        L->V[i].proximo = i + 1;
    L->V[max - 1].proximo = inv;
    L->inicio = inv;
    L->disponivel = 0;
}

int Obtencao_do_NO(Lista *L) {
    int resultado = L->disponivel;
    if (L->disponivel != inv)
        L->disponivel = L->V[L->disponivel].proximo;
    return resultado;
}

void Devolver_No_Disponivel_Lista(Lista *L, int i) {
    L->V[i].proximo = L->disponivel;
    L->disponivel = i;
}

void Reinicializar_Lista(Lista *L) {
    Iniciar_Lista(L);
}

int Numero_Elementos(Lista *L) {
    int i = L->inicio;
    int tamanho = 0;
    while (i != inv) {
        tamanho++;
        i = L->V[i].proximo; 
    }
    return tamanho;
}

void Imprimir_Lista(Lista *L) {
    int i = L->inicio;
    printf("\n\t Lista Atual \n\t");
    if (i == inv) printf("Lista vazia!");
    while (i != inv) {
        printf("[%d] ", L->V[i].r.chave);
        i = L->V[i].proximo;
    }
    printf("\n\n");
}

int Busca_Sequencial_Ordenada(Lista *L, Tipo_Chave ch) {
    int i = L->inicio;
    while (i != inv && L->V[i].r.chave < ch)
        i = L->V[i].proximo;
    if (i != inv && L->V[i].r.chave == ch)
        return i;
    else 
        return inv;
}

bool Inserir_Elemento_Ordenado(Lista *L, Registro r) {
    if (L->disponivel == inv)
        return false; 

    int anterior = inv;
    int i = L->inicio;
    Tipo_Chave ch = r.chave;

    while (i != inv && L->V[i].r.chave < ch) {
        anterior = i;
        i = L->V[i].proximo;
    }

    if (i != inv && L->V[i].r.chave == ch)
        return false;

    int novo_no = Obtencao_do_NO(L);
    L->V[novo_no].r = r;

    if (anterior == inv) { 
        L->V[novo_no].proximo = L->inicio;
        L->inicio = novo_no;
    } else { 
        L->V[novo_no].proximo = L->V[anterior].proximo;
        L->V[anterior].proximo = novo_no;
    }
    return true;
}

bool Excluir_Elemento_Lista(Lista *L, Tipo_Chave ch) {
    int anterior = inv;
    int i = L->inicio;

    while (i != inv && L->V[i].r.chave < ch) {
        anterior = i;
        i = L->V[i].proximo;
    }

    if (i == inv || L->V[i].r.chave != ch)
        return false; 

    if (anterior == inv)
        L->inicio = L->V[i].proximo;
    else
        L->V[anterior].proximo = L->V[i].proximo;

    Devolver_No_Disponivel_Lista(L, i); 
    return true;
}

int main() {
    setlocale(LC_ALL, "Portuguese");
    Lista minhaLista;
    Registro reg;
    int opcao, valor;

    Iniciar_Lista(&minhaLista);

    do {
        printf("MENU ESTRUTURA ESTÁTICA ENCADEADA\n");
        printf("1. Inserir Elemento\n");
        printf("2. Excluir Elemento\n");
        printf("3. Imprimir Lista\n");
        printf("4. Reinicializar Lista\n");
        printf("0. Sair\n");
        printf("Escolha uma opção: ");
        
        if (scanf("%d", &opcao) != 1) break;

        switch (opcao) {
            case 1:
                printf("Digite o valor para inserir: ");
                scanf("%d", &reg.chave);
                if (Inserir_Elemento_Ordenado(&minhaLista, reg))
                    printf("Sucesso: Elemento %d inserido!\n", reg.chave);
                else
                    printf("Erro: Lista cheia ou elemento duplicado.\n");
                break;

            case 2:
                printf("Digite o valor para excluir: ");
                scanf("%d", &valor);
                if (Excluir_Elemento_Lista(&minhaLista, valor))
                    printf("Sucesso: Elemento %d removido!\n", valor);
                else
                    printf("Erro: Elemento não encontrado.\n");
                break;

            case 3:
                Imprimir_Lista(&minhaLista);
                printf("Total de elementos: %d\n", Numero_Elementos(&minhaLista));
                break;

            case 4:
                Reinicializar_Lista(&minhaLista);
                printf("Lista reinicializada.\n");
                break;

            case 0:
                printf("Saindo...\n");
                break;

            default:
                printf("Opção inválida!\n");
        } 
    } while (opcao != 0);
    
    return 0;
}




