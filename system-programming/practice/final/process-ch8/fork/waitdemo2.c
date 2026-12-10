#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

void child_code(int delay){
    printf("child starts\n");
    // fflush(stdout); 
    sleep(10); 
    printf("child done\n"); 
    exit(17); // 십진수 17 -> 10001 (2진수) -> 0x11(16진수)
}

void parent_code(int child_pid){
    /**
     * wait : 성공 시 종료된 자식 프로세스의 pid를 리턴한다 !!!!! 
     * pid_t wait(int* status) : 자식 프로세스의 종료상태를 status에 저장받음 
     */

    int child_status = 0; 
    int high_8 = 0; 
    int low_7 = 0; 
    int bit_7 = 0; 

    int wait_rv = wait(&child_status); 
    printf("%d, %d, status : 0x%x\n", child_pid, wait_rv, child_status);

    // && : 논리 and 연산자 
    // & : 비트 AND 연산자 
    high_8 = child_status >> 8; 
    bit_7 = child_status & 0x80; 
    // 0000 0000 1000 0000
    
    low_7 = child_status & 0x7f;
    // 0000 0000 0111 1111
    printf("status: exit=%d, core=%d, sig=%d\n", high_8, bit_7, low_7); 
}

int main(){
    pid_t pid; 
    pid = fork(); 
    if(pid == 0){
        child_code(2); 
    }else{  
        // 부모에서 pid = fork의 결과는 pid에 자식 pid가 저장된다 !!!! 
        parent_code(pid); 
    }
    return 0;
}