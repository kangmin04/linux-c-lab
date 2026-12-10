#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

/*
 * waitdemo3 : 자식이 "시그널로 죽었을 때" status에 뭐가 찍히는지 보기
 *
 * 사용법
 *   ./waitdemo3          자식이 30초 sleep → 다른 터미널에서 kill -신호 <자식pid>
 *   ./waitdemo3 exit     자식이 exit(17)로 정상 종료
 *   ./waitdemo3 segv     자식이 NULL 역참조 → SIGSEGV(11), core 대상
 *   ./waitdemo3 abort    자식이 abort()    → SIGABRT(6),  core 대상
 *   ./waitdemo3 term     자식이 자기 자신에게 SIGTERM(15) → core 없음
 *
 * core 비트를 1로 보려면 같은 셸에서 먼저:  ulimit -c unlimited
 *
 * 핸들러(signal())는 설치하지 않는다.
 * 핸들러가 시그널을 잡아버리면 자식은 "시그널로 죽지" 않으므로 sig 칸이 0이 된다.
 */

void child_code(const char *mode){
    printf("child pid=%d, mode=%s\n", getpid(), mode);
    fflush(stdout);

    if(strcmp(mode, "exit") == 0){
        exit(17);
    }else if(strcmp(mode, "segv") == 0){
        int *p = NULL;
        *p = 1;                       // SIGSEGV
    }else if(strcmp(mode, "abort") == 0){
        abort();                      // SIGABRT
    }else if(strcmp(mode, "term") == 0){
        kill(getpid(), SIGTERM);      // 자기 자신에게 SIGTERM
    }

    // mode == wait : 바깥에서 kill 해주길 기다림
    printf("다른 터미널에서:  kill -QUIT %d   (또는 -SEGV, -TERM, -KILL ...)\n", getpid());
    fflush(stdout);
    sleep(30);
    printf("child done (아무도 안 죽임)\n");
    exit(0);
}

void parent_code(pid_t child_pid){
    int child_status = 0;
    pid_t wait_rv = wait(&child_status);   // 자식이 "어떻게든" 끝날 때까지 블록

    int high_8 = (child_status >> 8) & 0xFF;
    int bit_7  = child_status & 0x80;
    int low_7  =  child_status & 0x7F;

    printf("\n[parent] child=%d, wait_rv=%d, status=0x%04x\n",
           child_pid, wait_rv, child_status);
    printf("[parent] 비트 분해  : exit=%d, core=%d, sig=%d\n", high_8, bit_7, low_7);

    // 같은 걸 매크로로 확인
    if(WIFEXITED(child_status))
        printf("[parent] 매크로     : 정상 종료, exit code=%d\n", WEXITSTATUS(child_status));
    else if(WIFSIGNALED(child_status))
        printf("[parent] 매크로     : 시그널 %d(%s)로 종료, core=%d\n",
               WTERMSIG(child_status), strsignal(WTERMSIG(child_status)),
               WCOREDUMP(child_status) ? 1 : 0);
}

int main(int argc, char *argv[]){
    const char *mode = (argc > 1) ? argv[1] : "wait";
    pid_t pid = fork();

    if(pid == -1){
        perror("fork");
        exit(1);
    }
    if(pid == 0)
        child_code(mode);
    else
        parent_code(pid);
    return 0;
}
