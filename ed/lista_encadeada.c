#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct
{
    int num;
} Elem;

typedef struct no{
    Elem element;
    struct no *next;
} No;

typedef struct
{
    No *start;
} ListaSimplesmenteEncadeada; 

void create(ListaSimplesmenteEncadeada *list){
    list->start = NULL;
}

int empty_list(ListaSimplesmenteEncadeada list){
    return (list.start == NULL);
}

int amount_list(ListaSimplesmenteEncadeada list){
    No *current;
    int amt = 0;

    for (current = list.start; current != NULL; current = current->next){
        amt++;
    }
    return amt;
}

int start_insert(ListaSimplesmenteEncadeada *list, Elem new_element){
    No *new;

    if ((new = malloc(sizeof(No))) == NULL){
        return false;
    }

    new->element = new_element;
    new->next = list->start;
    list->start = new;

    return true;
}

int end_insert(ListaSimplesmenteEncadeada *list, Elem new_element){
    No *current, *new;

    if (empty_list(*list)){
        return start_insert(list, new_element);
    }

    current = list->start;
    while(current->next != NULL){
        current = current->next;
    }

    if((new = malloc(sizeof(No))) == NULL){
        return false;
    }

    // Se tiver algum erro pode está aqui!!
    new->element = new_element;
    current->next = new;
    new->next = NULL;
    return true;
}

void print_list(ListaSimplesmenteEncadeada list){
    No *current;

    for (current = list.start; current != NULL; current = current->next){
        printf("%d ", current->element.num);
    }
}

int research(ListaSimplesmenteEncadeada list, int num){
    No *current = list.start;
    while(current != NULL){
        if (current->element.num == num){
            return true;
        }
        current = current->next;
    }
    return false;
}

int remove_start(ListaSimplesmenteEncadeada *list, Elem *elem){
    No *current;
    if(empty_list(*list)) return false;
    current = list->start;
    list->start = current->next;
    *elem = current->element;
    free(current);
    return true;
}

int remove_end(ListaSimplesmenteEncadeada *list, Elem *elem){
    No *current, *previous = NULL;

    if (empty_list(*list)) return false;

    current = list->start;
    while(current->next != NULL){
        previous = current;
        current = current->next;
    }

    if (previous == NULL){
        return remove_start(list, elem);
    }

    *elem = current->element;
    previous->next = current->next;

    free(current);

    return true;
}

int remove_list(ListaSimplesmenteEncadeada *list, int num, Elem *elem){
    No *previous, *current;

    if (empty_list(*list)) return false;

    previous = NULL;
    current = list->start;

    while(current != NULL){
        if(current->element.num == num){
            if (previous == NULL) return remove_start(list, elem);
            
            previous->next = current->next;
            *elem = current->element;
            free(current);
            return true;
        }
        previous = current;
        current = current->next;
    }

    return false;
}

int remove_duplicates(ListaSimplesmenteEncadeada *list){
    No *externo, *interno, *previous_interno;

    for (externo = list->start; externo != NULL; externo = externo->next){
        previous_interno = externo;

        interno = externo->next;

        while(interno != NULL){

            if (externo->element.num == interno->element.num){
                previous_interno->next = interno->next;
                free(interno);
                interno = previous_interno->next;

                
            } else {
                previous_interno = interno;
                interno = interno->next;
            }
        }
        
    }
}

void sair(){
    printf("\n\nFechando Arquivo...");
    exit(0);
}

void menu(ListaSimplesmenteEncadeada *list){


    int section;
    printf("\n--- Menu ---\n");
    printf("1. Insert \n");
    printf("2. Show \n");
    printf("3. Research \n");
    printf("4. Remove End \n");
    printf("5. Research Remove \n");
    printf("6 Remove Repeated Numbers\n");
    printf("7. Quit \n");
    printf("\n\nSection: ");
    scanf("%d", &section);

    switch (section){
    case 1:
        Elem temp_number;
        printf("Number Insert: ");
        scanf("%d", &temp_number.num);
        end_insert(list, temp_number);
        break;
    case 2:
        print_list(*list);
        break;
    case 3:
        int num_research;
        printf("Number insert: ");
        scanf("%d", &num_research);
        if (research(*list, num_research)){
            printf("Elemento %d encontrado na lista.\n", num_research);
        } else{
            printf("Elemento %d NAO encontrado na lista.\n", num_research);
        }
        break;
    case 4:
        Elem elem_remove_end;
        if(remove_end(list, &elem_remove_end)){
            printf("Elemento %d removido do final.\n", elem_remove_end.num);
        } else {
            printf("Nao foi possivel remover. A lista esta vazia.\n");
        }
        break;
    case 5:
        int num_remove;
        Elem elem_removed;
        printf("Number insert: ");
        scanf("%d", &num_remove);
        if(remove_list(list, num_remove, &elem_removed)){
            printf("Elemento %d removido da lista.\n", elem_removed.num);
        } else {
            printf("Nao foi possivel remover. Elemento nao encontrado ou lista vazia.\n");
        }
        break;
    case 6:
        remove_duplicates(list);
        break;
    case 7:
        sair();
        break;
    default:
        printf("Section error.");
        break;
    }
}

int main(){
    ListaSimplesmenteEncadeada list;
    create(&list);

    while (true)
    {
        menu(&list);
    }
    

    return 0;
}