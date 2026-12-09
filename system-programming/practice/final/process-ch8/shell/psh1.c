#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
/**
 * fgets(buf, n, stream) : 
 *  최대 n-1글자를 읽고 마지막에 '\0'을 붙임. 
 *  개행('\n')을 만나면 개행까지 buf에 넣고 멈춤
 *  EOF(Ctrl+D)나 에러가 나면 NULL을 반환
 * 
 *  ls를 입력하고 엔터를 쳤을 때 buf의 상태는 이렇습니다.
    buf: [ 'l' | 's' | '\n' | '\0' | 0 | 0 ... ]

    엔터만 쳤을 때는 이렇습니다.
    buf: [ '\n' | '\0' | ... ]

    ls만 치면, *buf는 'l' 이고, 엔터만 치면 *buf는 '\n'이다. 
    */
#define MAXARGS 20
#define ARGLEN 100

char* make_string(char* buf); 
int execute(char* arg_list[]); 

int main(void){
    int num_args = 0; 
    char buf[ARGLEN + 1] = {0}; 
    char* arg_list[MAXARGS + 1] = {0}; 

    while(num_args < MAXARGS){
        printf("arg[%d]: ", num_args); 
        fflush(stdout);

        if(fgets(buf, ARGLEN, stdin) && *buf != '\n'){
            arg_list[num_args++] = make_string(buf); 
        }else{ // 입력에서 엔터 누름 
            if(num_args > 0){ 
                arg_list[num_args] = NULL; // argv 끝 표시 
                execute(arg_list); 
                // num_args = 0; 
            }
        }
    }
    return 0; 
}


int execute(char* arg_list[]){
    execvp(arg_list[0], arg_list);  // ls 출력하고 exit()하게됨. 돌아갈 Psh1코드 자체가 없음. -> 프로세스 종료되고, 원래 bash 프롬프트로 넘어감 
    perror("exec err"); 
    exit(1); 
}

/*
    buf는 루프마다 재사용되는 배열. 
    arg_list[num_args] = buf였다면, 포인터가 전달됨 --> 모든 인자가 같은 buf를 가리킴 ==> 그래서 malloc으로 독립된 공간을 만들어 복사하는것 
*/
char* make_string(char* buf){
    buf[strlen(buf) - 1] = '\0'; // 개행 제거 (개행 안지우면 execvp("ls\n", ...)형태가 된다 )
    char* cp = (char* )malloc(strlen(buf) + 1); // + 1은 '\0'자리다!!!! 
    if(cp == NULL){
        fprintf(stderr, "no mem available\n"); 
        exit(EXIT_FAILURE); 
    }
    strncpy(cp, buf, strlen(buf) + 1); // cp에 '\0'까지 복사한다. 
    return cp; 
}
