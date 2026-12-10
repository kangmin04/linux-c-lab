#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAXARGS 20
#define ARGLEN 100

char* make_string(char* buf){
    int len = strlen(buf); 
    buf[len - 1] = '\0'; 
    char* cp = (char* )malloc(len); 
    strncpy(cp, buf, len); 
    return cp; 
}

int execute(char** arg_list){

    pid_t pid = fork(); 
    int status; 
    if(pid == -1){
        printf("err\n"); 
    }else if(pid == 0){
        execvp(arg_list[0], arg_list);
        perror("exit err"); 
    }else{
        // wait(&status);  
        while(wait(&status) != pid)
            ;
        
        printf("child process(%d) Done. exit: %d, core: %d, sig: %d\n", pid, status >> 8, status & 0x80, status & 0x7f ); 
    }
}

int main(){
    int num_args = 0; 
    char buf[ARGLEN + 1] = {0}; 
    char* arg_list[MAXARGS + 1] = {0}; 

    while(num_args < MAXARGS){
        printf("args[%d]: ", num_args); 
        fflush(stdout); 

        if(fgets(buf, ARGLEN, stdin) && buf[0] != '\n'){
            arg_list[num_args++] = make_string(buf); 
        }else{
            if(num_args > 0){
                arg_list[num_args] = NULL; // 까먹지말고 꼭 해주자 !!! 
                execute(arg_list); 
                num_args = 0;
            }
        }
    }


    
}