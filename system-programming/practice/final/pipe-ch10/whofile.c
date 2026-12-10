#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>

int main(){
    int fd;
    int pid;  

    if((pid = fork()) == -1){
        perror("err"); 
        exit(1); 
    }else if(pid == 0){ // 자식은 부모와 동일한 fd를 받음
        close(1);  // 자식 쪽에서 1(stdout) 끊음. 
        fd = creat("userlist", 0644); // 가장 낮은 fd인 1을 할당받음 
        execlp("who", "who", NULL); 

        perror("ececlp"); 
        exit(1);
    }else{
        wait(NULL); 
        printf("DONE\n"); 
    }
    return 0; 
}