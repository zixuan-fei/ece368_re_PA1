#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "shell_array.h"
#include "shell_list.h"


int main(int argc, char*argv[]){
    if (argc != 4){
        return EXIT_FAILURE;
    }

    if (strcmp(argv[1], "-a") == 0){
        int size = 0;
        long n_comp = 0;
        long *arrary = Array_Load_From_File(argv[2], &size);
        if (arrary == NULL){
            return EXIT_FAILURE;
        }

        Array_Shellsort(arrary, size, &n_comp);
        printf("%ld\n", n_comp);

        if (Array_Save_To_File(argv[3], arrary, size) != size){
            free(arrary);
            return EXIT_FAILURE;
        }
        free(arrary);
        return EXIT_SUCCESS;
    }

    if (strcmp(argv[1], "-l") == 0){
        int status = 0;
        long n_comp = 0;
        Node *list = List_Load_From_File(argv[2], &status);
        if (status != 0 ){
            return EXIT_FAILURE;
        }

        list = List_Shellsort(list, &n_comp);
        printf("%ld\n", n_comp);

        if (List_Save_To_File(argv[3], list) < 0){
            Node *curr = list;
                while( curr != NULL){
                Node *temp = curr;
                curr = curr->next;
                free(temp);
            }
            return EXIT_FAILURE;
        }

        Node *curr = list;
        while( curr != NULL){
            Node *temp = curr;
            curr = curr->next;
            free(temp);
        }
        return EXIT_SUCCESS;
    }
    return EXIT_FAILURE;
}



