#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <ctype.h>

int total_words = 0; 
pthread_mutex_t counter_lock = PTHREAD_MUTEX_INITIALIZER; 
/*
    PTHREAD_MUTEX_INITIALIZER 매크로 사용 시 pthread_mutex_init(), pthread_mutex_destroy() 할 필요없음. 
    BUT 동적 할당된 메모리에는 사용불가 !! 
    전역 및 static 변수에만 사용 가능. 
*/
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
            pthread_mutex_lock(&counter_lock); 
            total_words++; 
            pthread_mutex_unlock(&counter_lock); 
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
    pthread_create(&t1, NULL, count_words, av[1]); 
    pthread_create(&t2, NULL, count_words, av[2]); 

    pthread_join(t1, NULL); 
    pthread_join(t2, NULL); 

    printf("Total words: %d\n", total_words);
    return 0; 
}