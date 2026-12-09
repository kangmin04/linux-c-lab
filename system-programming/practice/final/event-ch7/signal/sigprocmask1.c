#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include<stdlib.h>

int main(void){
    sigset_t sig_set; 
    int count; 

    sigemptyset(&sig_set); 
    sigaddset(&sig_set, SIGINT); // SIGINT를 시그널집합(signal mask)에 추가!!! 
    sigprocmask(SIG_BLOCK, &sig_set, NULL);  // sigprocmask에서 현재 프로세스의 시그널 마스크를 변경한다 !!!!!!! 
    /**
     *  SIG_BLOCK : sig_set에 지정된 signal을 차단 목록에 추가. 
     *  SIG_UNBLOCK : sig_set에 지정된 signal들 차단 해제 
     *  SIG_SETMASK : sig_set에 지정된 signal만 차단하도록 mask를 새로 지정 
     */ 

    for(count = 3; 0 < count ; count--){
        printf("count %d\n", count); 
        sleep(1); 
    }
    printf("Uunblocking SIGINT ... \n"); 
    sigprocmask(SIG_UNBLOCK, &sig_set, NULL); 
    printf("press C\n");
    while(1); 
    exit(0);  

}