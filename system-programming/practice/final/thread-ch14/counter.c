#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct  {
    char* filename ; 
    int count; 
}arg_set; 

void* count_words(void* param); 

int main(int ac, char* av[]){
    pthread_t t1, t2; 
    arg_set arg1, arg2; 

    if(ac != 3){
        exit(1); 
    }

    arg1.filename = av[1]; 
    arg1.count = 0; 

    arg2.filename = av[2]; 
    arg2.count = 0; 

    pthread_create(&t1, NULL, count_words, (void *)&arg1); 
    pthread_create(&t2, NULL, count_words, (void *)&arg2); 

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("P1 : %d\n", arg1.count); 
    printf("P2 : %d\n", arg2.count); 
    printf("P1 + P2 : %d\n", arg1.count + arg2.count); 
    return 0; 
}

void* count_words(void* param){
    arg_set* arg_p = (arg_set* )param; 
    int c, prevc = '\0'; 

    FILE* fp = fopen(arg_p->filename, "r"); 
    if(fp == NULL){
        exit(1); 
    }

    while((c=getc(fp)) != EOF){
        if(!isalnum(c) && isalnum(prevc)){
            arg_p->count++; 
        }
        prevc = c; 
    }

    fclose(fp); 
    return NULL; 
}