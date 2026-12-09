#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <sys/time.h>
#include <stdlib.h> 

// struct itimerval {
//     struct timeval it_value; // 처음 시그널 시간 
//     struct timeval it_interval; // 앞으로 반복하여 깰 시간 
// }; 

// struct timeval {
//     time_t tv_sec; // 초
//     suseconds_t tv_usec; //마이크로초 
// }; 

void count_down(int signum){
    static int num = 10; 
    printf("%d..", num--); 
    fflush(stdout); 

    if(num < 0){
        printf("DONE\n"); 
        exit(EXIT_SUCCESS); 
    }
}

int set_ticker(int n_msec){
    struct itimerval new_timeset; 
    struct itimerval old_timeset; 
    long n_sec, n_usec; 
    n_sec = (long)n_msec / 1000; 
    n_usec = ((long)n_msec % 1000) * 1000; 

    new_timeset.it_value.tv_sec = n_sec; 
    new_timeset.it_value.tv_usec = n_usec; 

    new_timeset.it_interval.tv_sec = n_sec; 
    new_timeset.it_interval.tv_usec = n_usec; 
    return setitimer(ITIMER_REAL,&new_timeset,&old_timeset); 
}

int main(){
    signal(SIGALRM, count_down);
    // signal(SIGALRM, ); 
    
    if(set_ticker(500) == -1){
        perror(NULL); 
        exit(EXIT_FAILURE); 
    }else{
        while(1){
            pause(); 
        }
    }
    return 0; 
}