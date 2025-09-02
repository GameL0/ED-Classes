#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>


#define MAX_CONTATOS 100

typedef struct
{
    char nome[50];
    char sobrenome[50];
    char telefone_residencial[20];
    char telefone_trabalho[20];
    char celular[20];
    bool ativo; //flag para indicar se a posição está sendo usada
} Contato;

void limpar_buffer(){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void merge(Contato contatos[], int start, int half, int end){
    int p1 = half - start + 1;
    int p2 = end - half;
    

    Contato temp_p1[p1], temp_p2[p2];

    for (int i = 0; i < p1; i++){
        temp_p1[i] = contatos[start + i];
    }
    for (int j = 0; j < p2; j++){
        temp_p2[j] = contatos[half + 1 + j];
    }

    int m = 0;
    int n = 0;
    int q = start;

    while(m < p1 && n < p2){
        if (strcmp(temp_p1[m].nome, temp_p2[n].nome) <= 0){
            contatos[q] = temp_p1[m];
            m++;
        } else {
            contatos[q] = temp_p2[n];
            n++;
        }
        q++;
    }

    while (m < p1){
        contatos[q] = temp_p1[m];
        m++;
        q++;
    }

    while(n < p2){
        contatos[q] = temp_p2[n];
        n++;
        q++;
    }

}

void merge_sort(Contato contatos[], int start, int end){
    int half;

    if (start < end){
        half = (start + end) / 2;
        merge_sort(contatos, start, half);
        merge_sort(contatos, half + 1, end);
        merge(contatos, start, half, end);
    }
}

void fix_name(char *nome){
    nome[strcspn(nome, "\n")] = '\0';

    int len = strlen(nome);

    if (len == 0){
        printf("Nome vazio\n");
        return;
    }

    int i = len - 1;
    while (i >= 0 && isspace((unsigned char)nome[i])){
        i--;
    }
    nome[i + 1] = '\0';
    

    int n = 0;
    while(nome[n] != '\0' && isspace((unsigned char)nome[n])){
        n++;
    }

    if (n > 0){
        int j = 0;
        while(nome[n] != '\0'){
            nome[j] = nome[n];
            j++;
            n++;
        }
        nome[j] = '\0';
    }

    for (int l = 0; nome[l] != '\0'; l++){
        nome[l] = toupper(nome[l]);
    }
}

int name_check(char *nome){
    int len = strlen(nome);

    if (len == 0) return 1;

    for (int i = 0; i < len; i++){
        if (!isalpha(nome[i]) && nome[i] != ' ' && nome[i] != '-') return 1;

        if (i < len - 1){
            if(nome[i] == ' ' && nome[i + 1] == ' ') return 1;
            if(nome[i] == '-' && nome[i + 1] == '-') return 1;
            if(nome[i] == ' ' && nome[i + 1] == '-') return 1;
            if(nome[i] == '-' && nome[i + 1] == ' ') return 1;
        }
    }

    return 0; 
}


void print_contato(Contato contato, int i)
{
    printf("\n%d - %s %s", i, contato.nome, contato.sobrenome);
    printf("\nCelular: %s", contato.celular);
    printf("\nTelefone residencial: %s", contato.telefone_residencial);
    printf("\nTelefone de Trabalho: %s\n", contato.telefone_trabalho);
}

void listar_contatos(Contato contatos[], int *num_contatos){
    //Alterar isso aqui, fiz algo temporario
    for (int i = 0; i < *num_contatos; i++){
        if(contatos[i].ativo == true) print_contato(contatos[i], i);
    }
}

// NÃO MEXER DE JEITO NENHUM!!!
void adicionar_contato(Contato contatos[], int *num_contatos) {
    if (*num_contatos >= MAX_CONTATOS) {
        printf("A agenda está cheia. Não é possível adicionar mais contatos.\n");
        return;
    }

    // Limpa o buffer de entrada uma única vez antes de todas as leituras
    // para evitar problemas com entradas anteriores.
    limpar_buffer();

    // Formata o nome e adiciona o contato.
    char temp_nome[50];
    char temp_sobrenome[50];
    
    printf("\nInsira o nome do contato: ");
    fgets(temp_nome, sizeof(temp_nome), stdin);
    temp_nome[strcspn(temp_nome, "\n")] = 0; // Remove o '\n'

    printf("\nInsira o sobrenome do contato: ");
    fgets(temp_sobrenome, sizeof(temp_sobrenome), stdin);
    temp_sobrenome[strcspn(temp_sobrenome, "\n")] = 0; // Remove o '\n'

    fix_name(temp_nome);
    fix_name(temp_sobrenome);

    if (name_check(temp_nome) == 1 || name_check(temp_sobrenome) == 1) {
        printf("%s é um nome invalido\n", temp_nome);
        return;
    }

    strcpy(contatos[*num_contatos].nome, temp_nome);
    strcpy(contatos[*num_contatos].sobrenome, temp_sobrenome);

    // Adicionar info cel, tel_res, tel_trab.
    // As verificações de validade devem ser adicionadas aqui.
    printf("\nInsira o numero celular do contato: ");
    fgets(contatos[*num_contatos].celular, sizeof(contatos[*num_contatos].celular), stdin);
    contatos[*num_contatos].celular[strcspn(contatos[*num_contatos].celular, "\n")] = 0;

    printf("\nInsira o numero do telefone residencial do contato: ");
    fgets(contatos[*num_contatos].telefone_residencial, sizeof(contatos[*num_contatos].telefone_residencial), stdin);
    contatos[*num_contatos].telefone_residencial[strcspn(contatos[*num_contatos].telefone_residencial, "\n")] = 0;

    printf("\nInsira o numero do telefone de trabalho do contato: ");
    fgets(contatos[*num_contatos].telefone_trabalho, sizeof(contatos[*num_contatos].telefone_trabalho), stdin);
    contatos[*num_contatos].telefone_trabalho[strcspn(contatos[*num_contatos].telefone_trabalho, "\n")] = 0;

    contatos[*num_contatos].ativo = true;
    *num_contatos = *num_contatos + 1;

    // ordenar_agenda(); // Você pode descomentar esta linha quando a função estiver pronta.

    printf("Contato adicionado com sucesso!\n");

    merge_sort(contatos, 0, *num_contatos - 1);
}

void ordenar_agenda(Contato contatos[], int *num_contatos){
    //Algoritmo de ordenação
    // merge_sort(contatos, 0, num_contatos - 1);

    listar_contatos(contatos, num_contatos);
}

void buscar_contato(Contato contatos[], int *num_contatos){
    //Algoritmo que busca o contato
    if (*num_contatos <= 0){
        printf("\nNão existem contatos em sua agenda.\n");
        return;
    }
    limpar_buffer();
    
    int i;
    printf("\nInsira o indice do contato que vc quer buscar: ");
    scanf("%d", &i);
    print_contato(contatos[i], i);
}

void deletar_contato(Contato contatos[], int *num_contatos){
    if (*num_contatos <= 0){
        printf("\nNão existem contatos em sua agenda.\n");
        return;
    }
    limpar_buffer();
    
    int i;
    printf("\nInsira o indice do contato que vc quer deletar: ");
    scanf("%d", &i);
    print_contato(contatos[i], i);
    contatos[i].ativo = false;
    printf("\nContato deletado com sucesso!!\n");
}



void sair(){
    printf("\n\nFechando Agenda...");
    exit(0);
}

void menu(Contato agenda[], int *num_contatos){
    int opc;
    printf("\n---- AGENDA ROBERTA ----\n");
    printf("\n 1- Adicionar contato;");
    printf("\n 2- Deletar contato;");
    printf("\n 3- Buscar contato;");
    printf("\n 4- Listar contatos;");
    printf("\n 5- Sair;");
    printf("\n\nInsira a opcao: ");
    scanf("%d", &opc);

    switch (opc)
    {
    case 1:
        adicionar_contato(agenda, num_contatos);
        break;
    case 2:
        deletar_contato(agenda, num_contatos);
        break;
    case 3:
        buscar_contato(agenda, num_contatos);
        break;
    case 4:
        listar_contatos(agenda, num_contatos);
        break;
    case 5:
        sair();
        break;
    default:
        break;
    }
}

int main(){
    Contato agenda[MAX_CONTATOS];
    int num_contatos = 0;

    

    for (int i = 0; i < MAX_CONTATOS; i++){
        agenda[i].ativo = false;
    }

    while(true)
    {
        menu(agenda, &num_contatos);
    }

    return 0;
}