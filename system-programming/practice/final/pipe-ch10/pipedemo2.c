#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define CHILD_MSG "CHILD: ~ \n"
#define PARENT_MSG "PARENT: ~ \n"

int main(){
    int pipe_fd[2] = {0}; 
    char buf[BUFSIZ] = {'\0'}; 
    int len = 0; 
    int read_len = 0;  

    if(pipe(pipe_fd) == -1){
        perror("pipe"); 
        exit(1); 
    }

    switch(fork()){
        case -1:
            perror("fork err"); 
            break; 
        case 0: 
            len = strlen(CHILD_MSG); 
            while(1){
                if(write(pipe_fd[1], CHILD_MSG, len) != len){
                    perror("write err"); 
                    exit(1);
                }
                sleep(5); // 5초마다 CHILD write
            }
            // break;    
        default: 
            len = strlen(PARENT_MSG); 
            while(1){
                if(write(pipe_fd[1] , PARENT_MSG, len) != len){
                    perror("write err"); 
                    exit(1);
                }
                sleep(1); 

                read_len = read(pipe_fd[0], buf, 100); 
                printf("read_len : %d\n", read_len); 

                if(read_len <= 0) break; 
                write(1, buf, read_len); 
            }


    return 0; 
}
}