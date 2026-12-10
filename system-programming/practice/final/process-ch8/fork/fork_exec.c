#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int globalVar = 10; // 전역이니까 code 영역 
int main(int ac, char* av[]){
    pid_t pid; 
    int localVar = 25; // 지역이니 stack 영역
    pid = fork(); 
    if(pid == 0){
        globalVar+=2; 
        localVar+=2; 
        printf("Child proces : [%d %d]\n", globalVar, localVar); 
    }else{
        globalVar-=2; 
        localVar-=2; 
        printf("Parent proces : [%d %d]\n", globalVar, localVar); 
    }
    return 0;
}