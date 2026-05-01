#include <stdlib.h>
#include "sequence.h"
long *Generate_2p3q_Seq(int n, int *seq_size){


//



    if (n <= 1){
        *seq_size = 0;
        long*none_val = (long*)malloc(0);
        if (none_val == NULL){
            return NULL;
        }
        return none_val;
        
    }

    //if (n >1)
    int capacity = 16;
    long *seq = (long*)malloc(capacity * sizeof(long));
    if(seq == NULL){
        *seq_size = 0;
        return NULL;
    }

    int pot_2 = 0;
    int pot_3 = 0;
    long cand_2 = 0;
    long cand_3 = 0;
    int ind = 0;
    seq[ind] = 1;
    long next_seq = 0;

    while(next_seq < n){
        cand_2 = seq[pot_2] * 2;
        cand_3 = seq[pot_3] * 3;

        if (cand_2 < cand_3){
            next_seq = cand_2;
            pot_2++;
        }
        else if (cand_2 > cand_3){
            next_seq = cand_3;
            pot_3++;
        }
        else{
            next_seq = cand_2;
            pot_2++;
            pot_3++;
        }
        if (next_seq >= n){
            break;
        }
        ind++;

        if (ind>= capacity){
            capacity *= 2;
            long *new_seq = (long*)realloc(seq, capacity * sizeof(long));
            if (new_seq == NULL){
                free(seq);
                *seq_size = 0;
                return NULL;
            }
            seq = new_seq;
        }
        seq[ind] = next_seq;
    }
    *seq_size = ind + 1;

    long *final_seq = (long*)realloc(seq, (ind + 1)*sizeof(long));
    if (final_seq == NULL){
        free(seq);
        *seq_size = 0;
        return NULL;
    }
    seq = final_seq;
    return seq;

}
