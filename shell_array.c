#include <stdio.h>
#include <stdlib.h>
#include "shell_array.h"
#include "sequence.h"

long *Array_Load_From_File(char *filename, int *size){

    *size = 0;

    FILE *fp = NULL;
    fp = fopen(filename, "rb");
    if (fp == NULL){
        *size = 0;
        return NULL;
    }

    fseek(fp, 0, SEEK_END);
    long num_by = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    long num_long = num_by / (long)sizeof(long);

    long *arr = (long*)malloc(num_long * sizeof(long));
    if (arr == NULL && num_long != 0){
        *size = 0;
        fclose(fp);
        return NULL;
    }

    size_t read_arr = fread(arr, sizeof(long), num_long, fp);
    if (read_arr != num_long){
        free(arr);
        *size = 0;
        fclose(fp);
        return NULL;
    }
    //fread(arr, sizeof(long), num_long, fp);
    fclose(fp);

    *size = num_long;
    return arr;

}

int Array_Save_To_File(char *filename, long *array, int size){
    if (array == NULL){
        return -1;
    }

    FILE *fp = NULL;
    fp = fopen(filename, "wb");
    if (fp == NULL){
        return -1;
    }

    size_t file_write = fwrite(array, sizeof(long), size, fp );
    fclose(fp);
    return (int)file_write;

}

static void insertion_sorting(long *a, int n, int k, long *n_comp ){
    long temp;
    for (int j = k; j < n; j++){
        temp = a[j];
        int i = j;
        while(i >= k){
            (*n_comp)++;
            if (a[i-k] > temp){
            a[i] = a[i-k];
            i = i-k;
            }
            else{
                break;
            }
        }
        a[i] = temp;
    }
}

void Array_Shellsort(long *array, int size, long *n_comp){
    *n_comp = 0;
    if (array == NULL){
        return;
    }
    
    

    int seq_size = 0;
    long *seq = Generate_2p3q_Seq(size, &seq_size);

    if (seq == NULL){
        insertion_sorting(array, size, 1, n_comp);
        return;
    }

    for (int i = seq_size - 1; i >= 0; i--){
        int k = seq[i];
        insertion_sorting(array, size, k, n_comp);
    }


    free(seq);

}
