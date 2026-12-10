#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <ctype.h>

int total_words = 0; // shared variable
pthread_mutex_t counter_lock = PTHREAD_MUTEX_INITIALIZER; 

void* count_words(void* param); 

int main(int ac, char* av[]){
    pthread_t t1, t2; 

    if(ac != 3){
        exit(1); 
    }

    pthread_create(&t1, NULL, count_words, (void *)av[1]); 
    pthread_create(&t2, NULL, count_words, (void *)av[2]); 

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("total words : %d\n", total_words); 
    return 0; 
}

void* count_words(void* param){
    char* filename = (char* )param; 
    int c, prevc = '\0'; 

    FILE* fp = fopen(filename, "r"); 
    if(fp == NULL){
        exit(1); 
    }

    while((c=getc(fp)) != EOF){
        if(!isalnum(c) && isalnum(prevc)){
            pthread_mutex_lock(&counter_lock); 
            total_words++; 
            pthread_mutex_unlock(&counter_lock); 
        }
        prevc = c; 
    }

    fclose(fp); 
    return NULL; 
}