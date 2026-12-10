#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <ctype.h>

struct arg_set {
    char* filename; 
    int count; 
}; 

void* count_words(void* param){
    struct arg_set* arg = (struct arg_set*)param; 
    FILE* fp = fopen(arg->filename, "r"); 
    if(fp == NULL){
        perror("e"); 
        exit(1); 
    }

    // int로 선언해야한다!!! NO char
    int c; 
    int prev = '\0'; 

    while((c = getc(fp)) != EOF){ 
        if(!isalnum(c) && isalnum(prev)){
            arg->count++; 
        }
        prev = c; 
    }

    fclose(fp); 
    return NULL; 
}

int main(int ac, char* av[]){

    if(ac != 3){
        perror("err"); 
        exit(1); 
    }
    pthread_t t1, t2; 
    struct arg_set arg1, arg2; 
    
    arg1.filename = av[1]; 
    arg1.count = 0; 
    arg2.filename = av[2]; 
    arg2.count = 0; 

    pthread_create(&t1, NULL, count_words, &arg1); 
    pthread_create(&t2, NULL, count_words, &arg2); 

    pthread_join(t1, NULL); 
    pthread_join(t2, NULL); 

    printf("Total words: %d\n", arg1.count + arg2.count);
    return 0; 
}