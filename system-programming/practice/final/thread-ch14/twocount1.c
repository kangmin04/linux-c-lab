#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <ctype.h>

int total_words = 0; 

void* count_words(void* param){
    char* filename = (char* )param; 
    FILE* fp = fopen(filename, "r"); 
    if(fp == NULL){
        perror("e"); 
        exit(1); 
    }

    int c; 
    int prev = '\0'; 

    while((c = getc(fp)) != EOF){ 
        if(!isalnum(c) && isalnum(prev)){
            total_words++; 
        }
        prev = c; 
    }

    fclose(fp); 
    return NULL; 
}

int main(int ac, char* av[]){
    pthread_t t1, t2; 
    pthread_create(&t1, NULL, count_words, av[1]); 
    pthread_create(&t2, NULL, count_words, av[2]); 

    pthread_join(t1, NULL); 
    pthread_join(t2, NULL); 

    printf("Total words: %d\n", total_words);
    return 0; 
}