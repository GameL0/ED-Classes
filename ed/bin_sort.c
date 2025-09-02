#include <stdio.h>

void insert_list(int list_num[], int n){
    for (int i = 1; i < n + 1; i++){
        printf("insira o numero: ");
        scanf("%d", &list_num[i]);
    }
}


void show_list(int list_num[], int n){
    for (int i = 1; i < n + 1; i++){
        printf("%d ", list_num[i]);
    }
}

void bin_sort(int list_num[], int n){
    int i = 1;
    while(i < n){
        if (list_num[i] != i){
            int temp_i = list_num[i];
            int temp_n = list_num[temp_i];
            list_num[temp_i] = list_num[i];
            list_num[i] = temp_n;
        }
        else{
            i++;
        }
    }
}




int main(){
    
    int n;
    printf("insira quantos espaços tem a lista: ");
    
    scanf("%d", &n);
    
    int list_num[n];

    insert_list(list_num, n);
    show_list(list_num, n);

    printf("\n");

    bin_sort(list_num, n);
    show_list(list_num, n);




    return 0;
}