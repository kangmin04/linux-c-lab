#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void wakeup(){
    printf("Waked up\n"); 
}

int main(void){
    signal(SIGALRM, wakeup); 
    printf("Sleep for 4s\n"); 
    alarm(4); /* unistd.h에 있음. 초 단위!!  */
    pause(); // 시그널 처리 될 때까지 block
    printf("RANdom\n"); 
    return 0; 
}