#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

void child_code(int delay){
    printf("child starts\n");
    // fflush(stdout); 
    sleep(delay); 
    printf("child done\n"); 
    exit(17);
}

void parent_code(int child_pid){
    /**
     * wait : 성공 시 종료된 자식 프로세스의 pid를 리턴한다 !!!!! 
     * pid_t wait(int* status) : 자식 프로세스의 종료상태를 status에 저장받음 
     */
    int wait_rv = wait(NULL); // 자식 프로세스가 종료할 때까지 대기 
    printf("%d, %d\n", child_pid, wait_rv);
}

int main(){
    pid_t pid; 
    int localVar = 25; // 지역이니 stack 영역
    pid = fork(); 
    if(pid == 0){
        child_code(2); 
    }else{  
        // 부모에서 pid = fork의 결과는 pid에 자식 pid가 저장된다 !!!! 
        parent_code(pid); 
    }
    return 0;
}