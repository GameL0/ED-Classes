#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int check_string(char string[], int array_size){

    if (isupper(string[0]) == 0 && islower(string[0]) == 0){
        return 1;
    }

    for (int i = 0; i < array_size; i++){
        if (!isalpha(string[i]) && string[i] != ' ' && string[i] != ','){
            return 1;
        }

        if (i != 0 && isupper(string[i])){
            return 1;
        }
    }

    return 0;
}

int main(){

    char temp_buffer[1024];
    int array_size;
    // char *finally_string = NULL;



    printf("Please, insert your message:\n");

    fgets(temp_buffer, sizeof(temp_buffer), stdin);

    temp_buffer[strcspn(temp_buffer, "\n")] = '\0';

    array_size = strlen(temp_buffer);

    if (check_string(temp_buffer, array_size) == 1){
        printf("%s\n", temp_buffer);
        printf("String is invalid\n");
    } else{
        printf("%s\n", temp_buffer);
        printf("String is valid\n");
    }

    // if (fgets(temp_buffer, sizeof(temp_buffer), stdin) != NULL){

    //     temp_buffer[strcspn(temp_buffer, "\n")] = '\0';

    //     finally_string = (char *) malloc(strlen(temp_buffer) + 1);

    //     if (finally_string  == NULL){
    //         printf("Erro");
    //         return 1;
    //     }
    //     strcpy(finally_string, temp_buffer);


        // printf("%s\n", finally_string);



        // free(finally_string);
    // }
    // else{
    //     printf("Erro ao ler a entrada.\n");
    // }


    return 0;
}