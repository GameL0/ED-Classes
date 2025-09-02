#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_CONTATOS 100

typedef struct {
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

void merge(Contato contatos[], int start, int half, int end, int campo) {
    int p1 = half - start + 1;
    int p2 = end - half;

    Contato temp_p1[p1], temp_p2[p2];

    for (int i = 0; i < p1; i++)
        temp_p1[i] = contatos[start + i];
    for (int j = 0; j < p2; j++)
        temp_p2[j] = contatos[half + 1 + j];

    int m = 0, n = 0, q = start;

    while (m < p1 && n < p2) {
        int cmp;
        if (campo == 0)
            cmp = strcmp(temp_p1[m].sobrenome, temp_p2[n].sobrenome);
        else
            cmp = strcmp(temp_p1[m].nome, temp_p2[n].nome);

        if (cmp <= 0)
            contatos[q++] = temp_p1[m++];
        else
            contatos[q++] = temp_p2[n++];
    }

    while (m < p1) contatos[q++] = temp_p1[m++];
    while (n < p2) contatos[q++] = temp_p2[n++];
}

void merge_sort(Contato contatos[], int start, int end, int campo) {
    if (start < end) {
        int half = (start + end) / 2;
        merge_sort(contatos, start, half, campo);
        merge_sort(contatos, half + 1, end, campo);
        merge(contatos, start, half, end, campo);
    }
}

void ordenar_contatos_ativos(Contato contatos[], int num_contatos, int campo) {
    if (num_contatos <= 1) {
        return;
    }

    Contato ativos_temp[MAX_CONTATOS];
    int indices_originais[MAX_CONTATOS];
    int count_ativos = 0;

    for (int i = 0; i < num_contatos; i++) {
        if (contatos[i].ativo) {
            ativos_temp[count_ativos] = contatos[i];
            indices_originais[count_ativos] = i;
            count_ativos++;
        }
    }

    if (count_ativos <= 1) {
        return;
    }

    merge_sort(ativos_temp, 0, count_ativos - 1, campo);

    for (int i = 0; i < count_ativos; i++) {
        contatos[indices_originais[i]] = ativos_temp[i];
    }
}

void fix_name(char *nome){
    int len = strlen(nome);

    if (len == 0){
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

void print_contato(Contato contato, int i){
    printf("\n%d - %s %s", i, contato.nome, contato.sobrenome);
    printf("\nCelular: %s", contato.celular);
    printf("\nTelefone residencial: %s", contato.telefone_residencial);
    printf("\nTelefone de Trabalho: %s\n", contato.telefone_trabalho);
}

void listar_contatos(Contato contatos[], int *num_contatos){
    for (int i = 0; i < *num_contatos; i++){
        if(contatos[i].ativo == true) print_contato(contatos[i], i + 1);
    }
}


void adicionar_contato(Contato contatos[], int *num_contatos) {
    
    // 1. Verifica se a agenda está cheia.
    if (*num_contatos >= MAX_CONTATOS) {
        printf("A agenda está cheia. Não é possível adicionar mais contatos.\n");
        return;
    }

    // 2. O novo contato será adicionado no final da lista atual.
    int indice_para_adicionar = *num_contatos;

    limpar_buffer();

    char temp_nome[50];
    char temp_sobrenome[50];
    
    printf("\nInsira o nome do contato: ");
    fgets(temp_nome, sizeof(temp_nome), stdin);

    printf("\nInsira o sobrenome do contato: ");
    fgets(temp_sobrenome, sizeof(temp_sobrenome), stdin);

    fix_name(temp_nome);
    fix_name(temp_sobrenome);

    if (name_check(temp_nome) == 1 || name_check(temp_sobrenome) == 1) {
        printf("Nome ou sobrenome inválido.\n");
        return;
    }

    strcpy(contatos[indice_para_adicionar].nome, temp_nome);
    strcpy(contatos[indice_para_adicionar].sobrenome, temp_sobrenome);

    printf("\nInsira o numero celular do contato: ");
    fgets(contatos[indice_para_adicionar].celular, sizeof(contatos[indice_para_adicionar].celular), stdin);
    contatos[indice_para_adicionar].celular[strcspn(contatos[indice_para_adicionar].celular, "\n")] = 0;

    printf("\nInsira o numero do telefone residencial do contato: ");
    fgets(contatos[indice_para_adicionar].telefone_residencial, sizeof(contatos[indice_para_adicionar].telefone_residencial), stdin);
    contatos[indice_para_adicionar].telefone_residencial[strcspn(contatos[indice_para_adicionar].telefone_residencial, "\n")] = 0;

    printf("\nInsira o numero do telefone de trabalho do contato: ");
    fgets(contatos[indice_para_adicionar].telefone_trabalho, sizeof(contatos[indice_para_adicionar].telefone_trabalho), stdin);
    contatos[indice_para_adicionar].telefone_trabalho[strcspn(contatos[indice_para_adicionar].telefone_trabalho, "\n")] = 0;

    contatos[indice_para_adicionar].ativo = true;
    
    // 3. Incrementa o contador total de contatos.
    *num_contatos = *num_contatos + 1;

    printf("Contato adicionado com sucesso!\n");

    ordenar_contatos_ativos(contatos, *num_contatos, 0); // 0 = ordenar por sobrenome
    ordenar_contatos_ativos(contatos, *num_contatos, 1); // 1 = ordenar por nome
}

void buscar_contato(Contato contatos[], int *num_contatos){
    if (*num_contatos <= 0){
        printf("\nNão existem contatos em sua agenda.\n");
        return;
    }
    limpar_buffer();
    
    int i;
    printf("\nInsira o indice do contato que vc quer buscar: ");
    scanf("%d", &i);

    if (i > 0 && i <= *num_contatos && contatos[i-1].ativo == true){
        print_contato(contatos[i-1], i);
    } else {
        printf("\nContato não existe ou índice inválido.\n");
    }
}

void deletar_contato(Contato contatos[], int *num_contatos){
    if (*num_contatos <= 0){
        printf("\nNão existem contatos em sua agenda.\n");
        return;
    }
    
    listar_contatos(contatos, num_contatos);
    
    limpar_buffer();
    
    int i;
    printf("\nInsira o indice do contato que vc quer deletar: ");
    scanf("%d", &i);

    if (i > 0 && i <= *num_contatos && contatos[i-1].ativo == true) {
        print_contato(contatos[i-1], i);
        contatos[i-1].ativo = false;
        printf("\nContato deletado com sucesso!!\n");
    } else {
        printf("\nContato não existe ou índice inválido.\n");
    }
}

void sair(){
    printf("\n\nFechando Agenda...\n");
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

    switch (opc) {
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
        printf("Opção inválida!\n");
        limpar_buffer();
        break;
    }
}

int main(){
    Contato agenda[MAX_CONTATOS];
    int num_contatos = 0;

    for (int i = 0; i < MAX_CONTATOS; i++){
        agenda[i].ativo = false;
    }

    while(true) {
        menu(agenda, &num_contatos);
    }

    return 0;
}