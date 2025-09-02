/*Dado um número no formato de string informe se ele
é um número inteiro ou real*/
#include <stdio.h>
#include <string.h>

int main(){

    char input_buffer[80];
    fgets(input_buffer, sizeof(input_buffer), stdin);

    printf("%s", input_buffer);



    return 0;
}