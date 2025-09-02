#include <stdio.h>
#include <stdlib.h>

void merge(int *v, int start, int half, int end){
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

        for (int j = 0, k = start; j < v_size; j++, k++){
            v[k] = temp[j];
        }
    }

    free(temp);
}

void merge_sort(int *v, int start, int end){
    int half;

    if (start < end){
        half = (start + end) / 2;
        merge_sort(v, start, half);
        merge_sort(v, half + 1, end);
        merge(v, start, half, end);
    }

}

void vector_insert(int *v, int end){
    for(int i = 0; i < end; i++){
        printf("Insert the number: ");
        scanf("%d", &v[i]);
    }
}

void vector_show(int *v, int end){
    for(int i = 0; i < end; i++){
        printf("%d ", v[i]);
    }
}

int main(){
    int v_size;
    printf("Please enter the vector size: ");
    scanf("%d", &v_size);

    int *v;

    v = (int *) malloc(v_size * sizeof(int));

    if (v == NULL){
        printf("Memory Allocated error.\n");
    }

    vector_insert(v, v_size);
    merge_sort(v, 0, v_size - 1);
    vector_show(v, v_size);

    free(v);

    return 0;
}