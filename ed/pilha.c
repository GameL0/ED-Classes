#include <stdio.h>
#include <stdlib.h>


typedef struct Node{
    int value;
    struct Node *next;
} Node;

typedef struct Pilha{
    Node *topper;
} Pilha;

void empilhar(int value, Pilha *p){
    Node *aux = (Node *) malloc(sizeof(Node));

    if (aux == NULL){
        printf("Alocação deu errado.\n");
        return;
    }

    aux->value = value;
    aux->next = p->topper;
    p->topper = aux;
}

void desempilha(Pilha *p){
    Node *aux = p->topper;

    if (aux == NULL){
        printf("Pilha Vazia.\n");
        return;
    }

    int temp_value;
    p->topper = aux->next;
    aux->next = NULL;
    temp_value = aux->value;
    free(aux);
}

void imprimir(Pilha *p){
    Node *aux = p->topper;

    if (aux == NULL){
        printf("Pilha vazia\n");
        return;
    }

    while(aux != NULL){
        printf("%d ", aux->value);
        aux = aux->next; 
    }
    printf("\n");
}


int main(){

    Pilha *p = malloc(sizeof(Node));

    if (p == NULL){
        printf("Erro na alocação.");
        return 0;
    }

    p->topper = NULL;
    printf("Qual o tamanho da pilha? ");
    int tam;
    scanf("%d", &tam);
    while (tam != 0)
    {
        printf("Digite o número: ");
        int number;
        scanf("%d", &number);
        empilhar(number, p);
        tam--;
    }

    while (p->topper != NULL)
    {
        imprimir(p);
        desempilha(p);
    }
    
    

    return 0;
}