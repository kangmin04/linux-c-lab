#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

#define MAXARGS 20
#define ARGLEN 100

int execute(char arg_list[][ARGLEN + 1]); 

int main(void){
    int num_args = 0; 
    char buf[ARGLEN + 1] = {0}; 
    char arg_list[MAXARGS + 1][ARGLEN + 1]; 

    memset(arg_list, 0, sizeof(arg_list)); 

    while(num_args < MAXARGS){
        printf("arg[%d]: ", num_args); 
        fflush(stdout);

        if(fgets(buf, ARGLEN, stdin) && *buf != '\n'){
            int len = strlen(buf); 
            buf[len-1] = '\0'; 
            strncpy(arg_list[num_args++], buf, len); 
        }else{ // 입력에서 엔터 누름 
            if(num_args > 0){ 
                arg_list[num_args][0] = '\0'; 
                execute(arg_list); 
                // num_args = 0; 
            }
        }
    }
    return 0; 
}


int execute(char arg_list[][ARGLEN+ 1]){
    char* list[MAXARGS + 1] = {NULL}; 
    int i = 0; 
    while(arg_list[i][0] != '\0' && i < MAXARGS){
        list[i] = arg_list[i]; 
        i++; 
    }
    execvp(list[0], list);  // ls 출력하고 exit()하게됨. 돌아갈 Psh1코드 자체가 없음. -> 프로세스 종료되고, 원래 bash 프롬프트로 넘어감 
    perror("exec err"); 
    exit(1); 
}
