#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(){
    pid_t mypid = getpid(); 
    printf("BEfore : mypid(%d)\n", mypid); 

    pid_t ret_from_fork = fork(); 

    sleep(1); 
    if(ret_from_fork == -1){
        printf("err"); 
    }else if(ret_from_fork == 0){
        printf("After 자식 : mypid(%d), fork(%d)\n", mypid, ret_from_fork); 
        printf("자식의 getpid : %d\n", getpid());
    }else{
        printf("After 부모: mypid(%d), fork(%d)\n", mypid, ret_from_fork); 
        printf("부모의 getpid : %d\n", getpid());
    }

    
    return 0;
}