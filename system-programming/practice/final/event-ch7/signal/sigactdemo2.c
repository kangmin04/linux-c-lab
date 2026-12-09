#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <pwd.h>

#define INPUTLEN 100

char* uid_to_name(uid_t uid){
    struct passwd* pw_ptr; 
    static char numstr[10]; 
    if((pw_ptr = getpwuid(uid)) == NULL){
        sprintf(numstr, "%d", uid); 
        return numstr; 
    }    
    return pw_ptr->pw_name; 
}

void inthandler(int signum, siginfo_t* siginfo, void* context){
    printf("Error Value %d, Signal Code %d\n", siginfo->si_errno, siginfo->si_code); 

    printf("sending UID %-8s\n" , uid_to_name(siginfo->si_uid)); 

    printf("Received SIGINT, called with : %d\n", signum); 
    sleep(signum); 
    printf("Leaving inthandler, done handling signal : %d\n", signum);
}

int main(){
    char x[INPUTLEN]; 

    // 핸들러 설정 
    struct sigaction new_handler; 
    new_handler.sa_sigaction = inthandler; 
    new_handler.sa_flags = SA_RESETHAND | SA_RESTART | SA_SIGINFO; 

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