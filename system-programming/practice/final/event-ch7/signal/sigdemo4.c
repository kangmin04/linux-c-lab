#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>

#define INPUTLEN 100

void(*prev_qhandler)(); 

void inthandler(int s){
    prev_qhandler = signal(SIGQUIT, SIG_IGN); // signal : 새 핸들러 등록하고, 바꾸기 직전의 핸들러를 리턴한다 !! !
    printf("Received SIGINT\n"); 
    sleep(2); 
    printf("Leaving inthandler\n");

    signal(SIGQUIT, prev_qhandler); 
}

void quithandler(int s){
    printf("Received SIGQUIT\n"); 
    sleep(3); 
    printf("Leaving quithandler\n");
}

int main(){
    char input[INPUTLEN]; 
    int nchars = 0; 

    signal(SIGINT, inthandler); 
    signal(SIGQUIT, quithandler); 

    do{
        printf("\nType a msg:\n");
        nchars = read(0, &input, INPUTLEN-1); 
        if(nchars == -1){
            perror("Read returned err"); 
        }else{
            input[nchars] = '\0'; 
            printf("u typed : %s\n", input); 
        }

    }while(strncmp(input, "quit", 4 ) != 0); 

    return 0; 
}