#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include<unistd.h>

int main(){
    int fd; 
    char line[100]; 

    fgets(line, 100, stdin); 
    printf("%s", line); 
    fgets(line, 100, stdin); 
    printf("%s", line); 
    fgets(line, 100, stdin); 
    printf("%s", line); 

    fd = open("/etc/passwd", O_RDONLY); 

    close(0); 
    int newfd = dup(fd); // 지금 fd3을 가장 낮은 fd인 0에 복사 -> fd 0, 3모두 /etc/passwd 파일에 대한 fd
    
    if(newfd != 0){
        perror("err"); 
        exit(1); 
    }

    close(fd); 
    fgets(line, 100, stdin); 
    printf("%s", line); 
    fgets(line, 100, stdin); 
    printf("%s", line); 
    fgets(line, 100, stdin); 
    printf("%s", line); 
    
    return 0;
}