#include <stdio.h>
#include <stdlib.h>
#include "shell_list.h"
#include "sequence.h"

Node *List_Load_From_File(char *filename, int *status){

    FILE *fp = NULL;
    fp = fopen(filename, "rb");
    if (fp == NULL){
        *status = -1;
        return NULL;
    }

    Node *head = NULL;
    Node *tail = NULL;
    long data;

    while( fread(&data, sizeof(long), 1, fp) == 1){
        Node *dummy = (Node*)malloc(sizeof(Node));

        if (dummy == NULL){
            Node *curr = head;
            while (curr != NULL){
                Node * clean = curr;
                curr = curr->next;
                free(clean); 
            }
            fclose(fp);
            *status = -1;
            return NULL;
        }

        dummy->value = data;
        dummy->next = NULL;



        if (head == NULL){
            head = dummy;
            tail = dummy;
        }
        else{
            tail->next = dummy;
            tail = dummy;
        }
    }
    fclose(fp);
    *status = 0;
    return head;

}

int List_Save_To_File(char *filename, Node *list){
    
    FILE *fp = NULL;
    fp = fopen(filename, "wb");
    if (fp == NULL){
        return -1;
    }

    int num = 0;
    Node *curr = list;

    while (curr != NULL){
        if (fwrite(&curr->value, sizeof(long), 1, fp) == 1){
            num +=1;
            curr = curr->next;
        }
        else{
            break;
        }
    }
    fclose(fp);
    return num;

}

// static void swap_node(Node *A, Node *prev_A, Node*B, Node *prev_B){
//     if (A->next == B){
//         prev_A->next = B;
//         A->next = B->next;
//         B->next = A;
//     }
//     else{
//         Node *tmp = B->next;
//         prev_A->next = B;
//         prev_B->next = A;
//         B->next = A->next;
//         A->next = tmp;
//     }
// }

static int length_linked_list(Node *head){
    int length_list = 0;
    while(head != NULL){
        length_list++;
        head = head->next;
    }
    return length_list;
}
static Node *bubble_sorting(Node *head, int k, int length_list, long *n_comp)
{
    if (head == NULL || head->next == NULL) {
        return head;
    }

    Node dummy;
    dummy.next = head;

    int upper_limit = length_list;

    while (upper_limit > k) {
        int swapped = 0;
        int last_swap = 0;
        int index = 0;

        Node *prev_A = &dummy;
        Node *A = dummy.next;

        Node *prev_B = prev_A;
        Node *B = A;

        for (int i = 0; i < k && B != NULL; i++) {
            prev_B = B;
            B = B->next;
        }

        while (A != NULL && B != NULL && index + k < upper_limit) {
            (*n_comp)++;

            if (A->value > B->value) {
                Node *old_A = A;
                Node *old_B = B;
                Node *old_B_next = B->next;

                if (A->next == B) {
                    prev_A->next = old_B;
                    old_A->next = old_B_next;
                    old_B->next = old_A;

                    prev_A = old_B;
                    A = old_A;

                    prev_B = old_A;
                    B = old_A->next;
                }
                else {
                    Node *old_A_next = A->next;

                    prev_A->next = old_B;
                    prev_B->next = old_A;

                    old_B->next = old_A_next;
                    old_A->next = old_B_next;

                    prev_A = old_B;
                    A = old_B->next;

                    prev_B = old_A;
                    B = old_A->next;
                }

                swapped = 1;
                last_swap = index + k;
            }
            else {
                prev_A = A;
                A = A->next;

                prev_B = B;
                B = B->next;
            }

            index++;
        }

        if (!swapped) {
            break;
        }

        upper_limit = last_swap;
    }

    return dummy.next;
}

Node *List_Shellsort(Node *list, long *n_comp){
    *n_comp = 0;

    int length_list = length_linked_list(list);
    int seq_size = 0;
    long *seq = Generate_2p3q_Seq(length_list, &seq_size);

    if (seq == NULL){
        list = bubble_sorting(list, 1, length_list, n_comp);
        return list;
    }

    for (int i = seq_size - 1; i >= 0; i--){
        int k = seq[i];
        list = bubble_sorting(list, k, length_list, n_comp);
    }

    free(seq);   
    return list;
}
