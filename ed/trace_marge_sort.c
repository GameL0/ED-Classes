#include <stdio.h>
#include <stdlib.h>

void merge(int *v, int start, int half, int end){
    printf("--- Iniciando a intercalacao --- \n");
    printf("  Sub-vetor 1: de v[%d] ate v[%d]\n", start, half);
    printf("  Sub-vetor 2: de v[%d] ate v[%d]\n", half + 1, end);
    
    int *temp;
    int v_size = (end - start) + 1;
    int p1 = start, p2 = half + 1;
    int end1 = 0, end2 = 0;
    
    temp = (int *) malloc(v_size * sizeof(int));

    if (temp != NULL){
        for(int i = 0; i < v_size; i++){
            if (!end1 && !end2){
                if (v[p1] < v[p2]){
                    temp[i] = v[p1++];
                }
                else{
                    temp[i] = v[p2++];
                }
            
                if (p1 > half) end1 = 1;
                if (p2 > end) end2 = 1;
            } else {
                if(!end1){
                    temp[i] = v[p1++];
                }
                else{
                    temp[i] = v[p2++];
                }
            }
        }
        
        printf("  Vetor temporario (intercalado): ");
        for(int i = 0; i < v_size; i++){
            printf("%d ", temp[i]);
        }
        printf("\n");

        for (int j = 0, k = start; j < v_size; j++, k++){
            v[k] = temp[j];
        }
    }

    printf("--- Intercalacao concluida --- \n\n");
    free(temp);
}

void merge_sort(int *v, int start, int end){
    int half;
    printf("Chamando merge_sort com: start = %d, end = %d\n", start, end);

    if (start < end){
        half = (start + end) / 2;
        printf("  Dividindo o vetor em duas partes...\n");
        printf("  Primeira parte: start = %d, half = %d\n", start, half);
        printf("  Segunda parte: half + 1 = %d, end = %d\n\n", half + 1, end);
        
        merge_sort(v, start, half);
        merge_sort(v, half + 1, end);
        
        merge(v, start, half, end);
        
        printf("Vetor atual apos a intercalacao: ");
        for(int i = start; i <= end; i++){
            printf("%d ", v[i]);
        }
        printf("\n\n");
    } else {
        printf("  Base da recursao alcancada. Sub-vetor de 1 elemento.\n\n");
    }

}

void vector_insert(int *v, int end){
    for(int i = 0; i < end; i++){
        printf("Insert the number: ");
        scanf("%d", &v[i]);
    }
}

void vector_show(int *v, int end, const char* message){
    printf("%s", message);
    for(int i = 0; i < end; i++){
        printf("%d ", v[i]);
    }
    printf("\n");
}

int main(){
    int v_size;
    printf("Please enter the vector size: ");
    scanf("%d", &v_size);

    int *v;
    v = (int *) malloc(v_size * sizeof(int));

    if (v == NULL){
        printf("Memory Allocated error.\n");
        return 1;
    }

    vector_insert(v, v_size);
    vector_show(v, v_size, "Vetor original: ");
    printf("\n--- Iniciando o Merge Sort --- \n\n");
    
    merge_sort(v, 0, v_size - 1);
    
    printf("--- Ordenacao concluida --- \n");
    vector_show(v, v_size, "Vetor final ordenado: ");

    free(v);

    return 0;
}