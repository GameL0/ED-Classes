#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct
{
    char name[20];
    float nota;
} Aluno;

typedef struct
{
    Aluno vetor[30];
} Turma;

void fix_name(char *name){
    name[strcspn(name, "\n")] = '\0';

    int len = strlen(name);

    if (len == 0){
        printf("Nome vazio\n");
        return;
    }

    int i = len - 1;
    while (i >= 0 && isspace((unsigned char)name[i])){
        i--;
    }
    name[i + 1] = '\0';

    
    int n = 0;
    while (name[n] != '\0' && isspace((unsigned char)name[n])){
        n++;
    }

    if (n > 0){
        int j = 0;
        while(name[n] != '\0'){
            name[j] = name[n];
            j++;
            n++;
        }
        name[j] = '\0';
    }

    for (int i = 0; name[i] != '\0'; i++){
        name[i] = toupper(name[i]);
    }
}

int name_check(char *name){
    int len = strlen(name);

    if (len == 0){
        return 1;
    }

    for (int i = 0; i < len; i++){
        if (!isalpha(name[i]) && name[i] != ' ' && name[i] != '-'){
            return 1;
        }

        if (i < len - 1){
            if(name[i] == ' ' && name[i + 1] == ' ') return 1;
            if(name[i] == '-' && name[i + 1] == '-') return 1;
            if(name[i] == ' ' && name[i + 1] == '-') return 1;
            if(name[i] == '-' && name[i + 1] == ' ') return 1;
        }
    }

    return 0;
}

void name_students_show(Aluno ed_turma[], int num_aluno, char name[]){
    int number_name_students = 0;

    int search_len = strlen(name);

    if (search_len == 0){
        printf("Por favor, insira um nome para pesquisar.\n");
        return;
    }

    for (int i = 0; i < num_aluno; i++){
        if(strncmp(ed_turma[i].name, name, search_len) == 0){
            number_name_students++;
        }
    }

    printf("Há %d alunos %s na turma\n", number_name_students, name);

}

void func_pass_rate(Aluno ed_turma[], int num_aluno){
    int approved_students = 0;
    double pass_rate;

    for (int i = 0; i < num_aluno; i++){
        if (ed_turma[i].nota >= 7){
            approved_students++;
        }
    }

    pass_rate = ((double) approved_students / (double) num_aluno) * 100;
    printf("a taxa de aprovação da turma é: %.2f%%\n", pass_rate);
}

void func_approved_student(Aluno ed_turma[], int num_aluno){
    int approved_students = 0;
    
    for (int i = 0; i < num_aluno; i++){
            if (ed_turma[i].nota >= 7){
            approved_students++;
        }
    }

    printf("%d alunos passaram na turma\n", approved_students);
}

void func_disapproval_student(Aluno ed_turma[], int num_aluno){
    int disapproval_students = 0;
    
    for (int i = 0; i < num_aluno; i++){
            if (ed_turma[i].nota < 7){
            disapproval_students++;
        }
    }

    printf("%d alunos que não passaram de ano\n", disapproval_students);
}

void bubble_sort_name(Aluno ed_turma[],int num_aluno){
    Aluno temp_aluno;

    for (int i = 0; i < num_aluno - 1; i++){
        for (int j = 0; j < num_aluno - 1 - i; j++){
            if (strncmp(ed_turma[j].name, ed_turma[j+1].name, sizeof(ed_turma[j].name)) > 0){
                temp_aluno = ed_turma[j];
                ed_turma[j] = ed_turma[j+1];
                ed_turma[j+1] = temp_aluno;
            }
        }
    }
}

// void show_turma(Aluno ed_turma[], int num_aluno){
//     if (num_aluno == 0){
//         printf("A turma está vazia.\n");
//         return;
//     }

//     bubble_sort_name(ed_turma, num_aluno);

//     printf("\n--------------------------------------------------\n");

//     for (int i = 0; i < num_aluno; i++){
//         printf("%d. %s\n", i + 1, ed_turma[i].name);
//     }

//     printf("--------------------------------------------------\n");
// }   

void bubble_sort_nota(Aluno ed_turma[], int num_aluno) {
    Aluno temp_aluno;


    for (int i = 0; i < num_aluno - 1; i++) {
        for (int j = 0; j < num_aluno - 1 - i; j++) {
            if (ed_turma[j].nota < ed_turma[j+1].nota) {
                temp_aluno = ed_turma[j];
                ed_turma[j] = ed_turma[j+1];
                ed_turma[j+1] = temp_aluno;
            }
        }
    }
}

void show_notas(Aluno ed_turma[], int num_aluno){
    if (num_aluno == 0){
        printf("A turma está vazia.\n");
        return;
    }

    bubble_sort_nota(ed_turma, num_aluno);
    bubble_sort_name(ed_turma, num_aluno);

        printf("\n---------- Notas da Turma ----------\n");
    for (int i = 0; i < num_aluno; i++) {
        printf("%d. Nome: %s, Nota: %.2f\n", i + 1, ed_turma[i].name, ed_turma[i].nota);
    }
    printf("------------------------------------------\n");
}

int remove_student(Aluno ed_turma[], int *num_aluno, char name_to_remove[]) {
    if (*num_aluno == 0) {
        printf("A turma esta vazia, nao ha alunos para remover.\n");
        return 0;
    }

    int found_index = -1; 

    for (int i = 0; i < *num_aluno; i++) {
        if (strcmp(ed_turma[i].name, name_to_remove) == 0) {
            found_index = i;
            break; 
        }
    }

    if (found_index == -1) {
        printf("Aluno '%s' nao encontrado na turma.\n", name_to_remove);
        return 0; 
    }

    for (int i = found_index; i < *num_aluno - 1; i++) {
        ed_turma[i] = ed_turma[i + 1];
    }

    (*num_aluno)--;

    printf("Aluno '%s' removido com sucesso.\n", name_to_remove);
    return 1;
}


int main(){

    Turma ed_turma;

    char input_buffer[100];
    int menu_control = 0;
    int num_aluno = 0;

    while(menu_control != 4){
        printf("\n\n-------- Menu ----------\n");
        printf("1 - Inserir Aluno\n");
        printf("2 - Remover Aluno\n");
        printf("3 - Mostrar Informacoes\n");
        printf("4 - Sair\n");
        printf("------------------------\n");

        if (fgets(input_buffer, sizeof(input_buffer), stdin) != NULL){
            sscanf(input_buffer, "%d", &menu_control);
        }

        switch(menu_control){
            case 1:
                if (num_aluno <= 30){
                    char temp_name[80];
                    float temp_nota;
                    printf("Por favor, insira o nome do estudante: ");
                    fgets(temp_name, sizeof(temp_name), stdin);
                    fix_name(temp_name);

                    if (name_check(temp_name) == 1){
                        printf("%s é um nome invalido\n", temp_name);
                        break;
                    }

                    strcpy(ed_turma.vetor[num_aluno].name, temp_name);

                    printf("Por favor, insira a nota: ");
                    if(fgets(input_buffer, sizeof(input_buffer), stdin) != NULL){
                        sscanf(input_buffer, "%f", &temp_nota);
                    }

                    ed_turma.vetor[num_aluno].nota = temp_nota;

                    printf("Estudante %s adicionado\n", ed_turma.vetor[num_aluno].name);

                    num_aluno++;
                } else{
                    printf("Turma cheia!\n");
                }
                break;
            case 2:
                if (num_aluno == 0) {
                    printf("A turma esta vazia, nao ha alunos para remover.\n");
                    break;
                }

                char name_remove[80];
                printf("Nome a ser removido: ");
                if(fgets(name_remove, sizeof(name_remove), stdin) != NULL){
                    fix_name(name_remove);
                    remove_student(ed_turma.vetor, &num_aluno, name_remove);
                }
                break;
            case 3:
                int menu_control_2 = 0;
                printf("\n\n-------------------------- Lista Informacoes --------------------------\n");
                printf("1 - Quantos alunos com nome **** tem na turma\n");
                printf("2 - para descobrir a taxa de aprovação da turma\n");
                printf("3 - para descobrir quantos alunos **** foram aprovados na turma\n");
                printf("4 - para descobrir quantos alunos **** foram reprovados na turma\n");
                printf("5 - Mostrar Turma\n");
                printf("-----------------------------------------------------------------------\n");

                if(fgets(input_buffer, sizeof(input_buffer), stdin) != NULL){
                    sscanf(input_buffer, "%d", &menu_control_2);
                }

                switch(menu_control_2){
                    case 1:
                        char find_name[80];
                        printf("por favor digite o nome para pesquisar: ");
                        fgets(find_name, sizeof(find_name), stdin);
                        fix_name(find_name);
                        name_students_show(ed_turma.vetor, num_aluno, find_name);
                        break;
                    case 2:
                        func_pass_rate(ed_turma.vetor, num_aluno);
                        break;
                    case 3:
                        func_approved_student(ed_turma.vetor, num_aluno);
                        break;
                    case 4:
                        func_disapproval_student(ed_turma.vetor, num_aluno);
                        break;
                    case 5:
                        show_notas(ed_turma.vetor, num_aluno);
                        break;
                    default:
                        printf("Numero invalido, tente novamente\n");
                        break;
                }
                break;
            case 4:
                printf("Fechando Arquivo...\n");
                break;
            default:
                printf("Numero invalido, tente novamente\n");
                break;
        }
    }


    return 0;
}