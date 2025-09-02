#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void insert_list(char list_num[][20], int n){
    for(int i = 1; i < n + 1; i++){
        printf("insira o numero: ");
        fgets(list_num[i], 20, stdin);

        list_num[i][strcspn(list_num[i], "\n")] = '\0'; // remove o \n
    }
}



void bin_sort(char list_num[][20], int n){

    int list_num_int[n];

    for (int i = 0; i < n; i++){
        sscanf(list_num[i], "%d", &list_num_int[i]);
    }

    int i = 1;
    while(i < n){
        if (list_num_int[i] != i){
            int temp_i = list_num_int[i];
            int temp_n = list_num_int[temp_i];
            list_num_int[temp_i] = list_num_int[i];
            list_num_int[i] = temp_n;
        }
        else{
            i++;
        }
    }
}

void show_list(char list_num[][20], int n){
    for (int i = 1; i < n + 1; i++){
        printf("%s ",list_num[i]);
    }
}


void radix_sort(char list_num[][20], int n){
    int max_len = 0;

    for (int i = 1; i < n + 1; i++){
        int len_atual = strlen(list_num[i]);

        if (len_atual > max_len){
            max_len = len_atual;
        }
    }

    for (int i = 1; i < n + 1; i++){
        int len_atual = strlen(list_num[i]);
        if (len_atual < max_len){
            char temp[20];
            sprintf(temp, "%0*d", max_len, atoi(list_num[i]));
            strcpy(list_num[i], temp);
        }
    }

    // Radix sort
    char output[n + 1][20];
    
    for (int pos = max_len - 1; pos >= 0; pos--){
        int count[10] = {0};

        for (int i = 1; i < n + 1; i++){
            int digit = list_num[i][pos] - '0';
            count[digit]++;
        }

        for (int i = 1; i < 10; i++){
            count[i] += count[i - 1];
        }

        for (int i = n; i >= 1; i--){
            int digit = list_num[i][pos] - '0';
            int idx = count[digit];
            strcpy(output[idx], list_num[i]);
            count[digit]--;
        }

        for (int i = 1; i <= n; i++){
            strcpy(list_num[i], output[i]);
        }
    }
} 

int main(){
    
    int n;

    printf("insira quantos espaços tem a lista: ");
    scanf("%d", &n);
    getchar();

    char list_num[n + 1][20];
    
    insert_list(list_num, n);
    // show_list(list_num, n);

    printf("\n");

    radix_sort(list_num, n);
    show_list(list_num, n);

    // bin_sort(list_num, n);


    return 0;
}