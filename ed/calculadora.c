#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct NodeInt{
    int value;
    struct NodeInt *prev;
    struct NodeInt *next;
} NodeInt;

typedef struct StackInt{
    NodeInt *top;
} StackInt;

void create_int(StackInt *p){
    p->top = NULL;
}

int empty_int(StackInt p){
    return p.top == NULL;
}

int push_int(StackInt *p, int value){
    NodeInt *new;

    if ((new = malloc(sizeof(NodeInt))) == NULL){
        printf("Erro ao alocar memoria.\n");
        return false;
    }

    new->value = value;
    new->next = p->top;
    p->top = new;

    return true;
}

int pop_int(StackInt *p, int *value){
    if (empty_int(*p)){
        printf("Lista vazia.\n");
        return false;
    }

    NodeInt *current;
    if((current = malloc(sizeof(NodeInt))) == NULL){
        printf("Erro ao alocar memoria.\n");
        return false;
    }

    current = p->top;
    p->top = current->next;
    *value = current->value;
    free(current);
    return true;
}

void show_int(StackInt p){
    if(empty_int(p)){
        printf("Lista vazia.\n");
        return;
    }

    NodeInt *current = p.top;

    while(current != NULL){
        printf("%d\n^\n|\n", current->value);
        current = current->next;
    }
}



int main(){

    StackInt p_int;
    int section = 0;
    create_int(&p_int);

    while(section != 4){
            printf("\n\n=== Pilha de Inteiros ===\n");
    printf("1. Inserir número a pilha.\n");
    printf("2. Apagar número da pilha.\n");
    printf("3. Mostrar toda a pilha.\n");
    printf("4. Fechar Programa.\n");
    printf("Comando: ");

    scanf("%d", &section);

    switch(section){
        case 1:
            int value_add;
            printf("Digite um número para add a pilha.\n");
            scanf("%d", &value_add);

            push_int(&p_int, value_add);
            break;
        case 2:
            int value_pop;
            if(pop_int(&p_int, &value_pop)){
                printf("valor %d removido da pilha.\n", value_pop);
            }
            break;
        case 3:
            show_int(p_int);
            break;
        case 4:
            printf("Fechando arquivo...");
            break;
        default:
        printf("Não entendi, digite novamente!\n");
        break;
        }
    }

    return 0;
}