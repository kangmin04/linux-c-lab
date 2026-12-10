#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include<unistd.h>

int main(){
    int fd; 
    char line[100]; 

    // fgets(line, 100, stdin); 
    // printf("%s", line); 
    // fgets(line, 100, stdin); 
    // printf("%s", line); 
    // fgets(line, 100, stdin); 
    // printf("%s", line); 

    fd = open("/etc/passwd", O_RDONLY); 

    int newfd = dup2(fd, 0); // 기존 fd의 값을 0으로 복사 후 0리턴. newfd의 값 : 0
    // printf("prev fd: %d\n", fd); 
    if(newfd != 0){
        perror("err"); 
        exit(1); 
    }

    close(fd); 
    // printf("afer fd: %d\n", fd); 
    for(int i = 0 ; i < 10; i++){

        fgets(line, 100, stdin); 
        printf("%s", line); 
        fgets(line, 100, stdin); 
        printf("%s", line); 
        fgets(line, 100, stdin); 
        printf("%s", line); 
    }
    return 0;
}