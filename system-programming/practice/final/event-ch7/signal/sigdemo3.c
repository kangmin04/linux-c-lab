#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>

#define INPUTLEN 100

void inthandler(int s){
    printf("Received SIGINT\n"); 
    sleep(2); 
    printf("Leaving inthandler\n");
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