#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define oops(m, x) { perror(m); exit(x);}

int main(int ac, char *av[]){
    int pipe_fd[2]; 
    int pid; 

    if(pipe(pipe_fd) == -1) oops("pipe", 1);
    
    if((pid = fork()) == -1) oops("fork", 1); 

    if(pid > 0){ // 부모는 자식의 출력을 읽는 입장. 
        close(pipe_fd[1]); // 쓰는 pipe_fd[1]은 필요없다. 
        // dup2(old, new) : new가 열려있으면, 먼저 닫는다 !!!! 이후 new가 old와 같은 곳을 가리키게 한다. (즉, close(0); dup(fd)와 동일하다 )
        if(dup2(pipe_fd[0], 0) == -1) oops("dup2", 1); 
        close(pipe_fd[0]); 

        printf("Parent execlp %s\n", av[2]); 
        execlp(av[2], av[2], NULL); 
        oops(av[2], 1); 
    }else{
        close(pipe_fd[0]); 
        if((dup2(pipe_fd[1], 1)) == -1) oops("pipe", 1); 
        close(pipe_fd[1]); 

        printf("CHild execlp %s\n", av[1]); 
        execlp(av[1], av[1], NULL); 
        oops(av[1], 1); 
    }

    return 0 ;
}

/*
부모 쪽을 단계별로 보면:
                 fd 0          fd 3             fd 4
pipe 직후        터미널        파이프(읽기)     파이프(쓰기)
close(fd[1])    터미널        파이프(읽기)      ✗
dup2(3, 0)      파이프(읽기)  파이프(읽기)       ✗    ← 터미널 연결은 여기서 자동으로 닫힘
close(fd[0])    파이프(읽기)    ✗             ✗     ← 이제 파이프 읽기 = 0번 하나뿐



dup2 전    [0] → 터미널        [3] → 파이프(읽기)
              │
              │ ① 0번 칸 비우기 (= 터미널 연결 close)
              ▼
           [0] → (빈칸)        [3] → 파이프(읽기)
              │
              │ ② 3번이 가리키는 걸 0번 칸에도 복사
              ▼
dup2 후    [0] → 파이프(읽기)  [3] → 파이프(읽기)

1. 왜 굳이 dup2를 하나: exec 때문

바로 앞의 데모처럼 내 코드가 직접 write(pipe_fd[1], ...), read(pipe_fd[0], ...)를 부른다면 dup2는 필요 없어요.

그런데 이 코드는 execlp로 ls나 wc 같은 남의 프로그램으로 바뀌어요.

- exec하면 코드와 변수는 전부 사라지고, pipe_fd라는 배열도 없어져요.
- fd 테이블은 exec 후에도 살아남아요. 그래서 fd 3, 4번은 여전히 열려 있어요.
- 그런데 ls는 3번에 파이프가 있다는 걸 몰라요. ls는 그냥 fd 1에 쓰고, wc는 그냥 fd 0에서 읽도록 만들어져 있어요.

dup2 없이 exec하면:   ls ──fd 1──▶ 터미널        (파이프 fd 4는 열려 있지만 아무도 안 씀)
dup2 후 exec하면:     ls ──fd 1──▶ 파이프 ──▶ fd 0── wc

∴ dup2는 파이프를, 프로그램이 원래 쓰는 0번과 1번 자리에 꽂아 주는 작업이에요. 셸의 ls | wc가 정확히 이렇게 동작해요
 */