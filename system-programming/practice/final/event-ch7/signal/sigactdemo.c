#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

#define INPUTLEN 100

void inthandler(int s){
    printf("Received SIGINT, called with : %d\n", s); 
    sleep(s); 
    printf("Leaving inthandler, done handling signal : %d\n", s);
}

int main(){
    char x[INPUTLEN]; 

    // 핸들러 설정 
    struct sigaction new_handler; 
    new_handler.sa_handler = inthandler; 
    // new_handler.sa_flags =  SA_RESTART; 
    new_handler.sa_flags = SA_RESETHAND | SA_RESTART; 

    sigset_t blocked; 
    sigemptyset(&blocked); 
    sigaddset(&blocked, SIGQUIT);
    new_handler.sa_mask = blocked;
    
    // 실제 타이머 등록
    if(sigaction(SIGINT, &new_handler, NULL) == -1){
        perror("sigaction"); 
        exit(EXIT_FAILURE); 
    }else{
        while(1){
            fgets(x, INPUTLEN, stdin); 
            printf("input: %s", x); 
        }
    }
    return 0; 
}