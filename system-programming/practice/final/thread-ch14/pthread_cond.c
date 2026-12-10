#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>

pthread_mutex_t mutex; 
pthread_cond_t cond; 

int data = 0; 


void* print(void* param){
    (void)param; 
    while(1){
        pthread_mutex_lock(&mutex); 
        printf("print: 락잡음 (1)\n"); 

        pthread_cond_wait(&cond, &mutex); 
        printf("pint: 꺠어남. data : %d\n", data); 
        // signal로 꺠어나서 pthread_cond_wait이 리턴하느 ㄴ순간엔 이미 lock잡음!! 
        // 그래서 바로 unlock해주는것. 
        pthread_mutex_unlock(&mutex); 
        printf("print: mutex unlock됨 \n"); 
    }
}

void* inc(void* param){
    (void)param; 
    while(1){
        pthread_mutex_lock(&mutex); // 처음에 대기하다가 condwait에서 얘가 락 풀고 cond 조건으로 대기들어가면서 inc가 락 잡음. 
        printf("inc: 락잡음 (2)\n"); 
        data++; 
        pthread_mutex_unlock(&mutex); 
        printf("inc : mutex unlock함\n"); 

        pthread_cond_signal(&cond); // 시그널 주면서 pthread_cond_wait깨어남 
        printf("inc ; signal 발생시킴 !! \n"); 
        sleep(1); 
    }
}
int main(){
    pthread_t t1, t2; 

    pthread_mutex_init(&mutex, NULL); 
    pthread_cond_init(&cond, NULL); 

    pthread_create(&t1, NULL, print, NULL);
    pthread_create(&t2, NULL, inc, NULL);

    pthread_join(t1, NULL); 
    pthread_join(t2, NULL); 

    pthread_mutex_destroy(&mutex); 
    pthread_cond_destroy(&cond); 
    return 0; 
}