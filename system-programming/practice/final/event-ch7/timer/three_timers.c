/*
 * three_timers.c
 * 인터벌 타이머 3종류를 동시에 켜고, 프로세스가 하는 일에 따라
 * 어떤 타이머가 얼마나 흘러가는지 비교하는 예제
 *
 *   ITIMER_REAL    : 실제 시간(벽시계)         -> 만료 시 SIGALRM
 *   ITIMER_VIRTUAL : 유저 모드 CPU 시간만       -> 만료 시 SIGVTALRM
 *   ITIMER_PROF    : 유저 + 커널 모드 CPU 시간  -> 만료 시 SIGPROF
 *
 * 세 단계로 각각 3초(벽시계 기준)씩 돌림
 *   1) 잠자기      : CPU 안 씀            -> REAL만 증가
 *   2) 유저 계산   : 반복문으로 CPU 사용  -> 셋 다 증가
 *   3) 시스템 콜   : read()로 커널에서 일 -> REAL, PROF는 증가 / VIRTUAL은 조금만
 *
 * 주의: SIGVTALRM, SIGPROF도 기본 동작은 "프로세스 종료"라서
 *       타이머를 켜기 전에 반드시 핸들러부터 등록해야 함
 */
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>
#include <sys/time.h>

#define TICK_MS   100   /* 세 타이머 모두 0.1초마다 시그널 */
#define PHASE_SEC 3

static volatile sig_atomic_t n_real = 0, n_virt = 0, n_prof = 0;

/* 핸들러 하나로 세 시그널을 받고, signum으로 구분 */
void on_timer(int signum)
{
    if (signum == SIGALRM)        n_real++;
    else if (signum == SIGVTALRM) n_virt++;
    else if (signum == SIGPROF)   n_prof++;
}

int set_ticker(int which, int n_msec)
{
    struct itimerval t;
    t.it_value.tv_sec     = n_msec / 1000;
    t.it_value.tv_usec    = (n_msec % 1000) * 1000;
    t.it_interval         = t.it_value;     /* 같은 간격으로 반복 */
    return setitimer(which, &t, NULL);      /* 이전 값은 필요 없으니 NULL */
}

double wall_now(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

void reset_counts(void) { n_real = n_virt = n_prof = 0; }

void report(const char *phase)
{
    printf("%-14s REAL %2d틱(%.1f초)  VIRTUAL %2d틱(%.1f초)  PROF %2d틱(%.1f초)\n",
           phase,
           (int)n_real, n_real * TICK_MS / 1000.0,
           (int)n_virt, n_virt * TICK_MS / 1000.0,
           (int)n_prof, n_prof * TICK_MS / 1000.0);
}

int main(void)
{
    double end;

    signal(SIGALRM,   on_timer);
    signal(SIGVTALRM, on_timer);
    signal(SIGPROF,   on_timer);

    if (set_ticker(ITIMER_REAL,    TICK_MS) == -1 ||
        set_ticker(ITIMER_VIRTUAL, TICK_MS) == -1 ||
        set_ticker(ITIMER_PROF,    TICK_MS) == -1) {
        perror("setitimer");
        exit(EXIT_FAILURE);
    }

    /* 1) 잠자기: pause()는 시그널 올 때까지 CPU를 안 씀 (깨우는 건 SIGALRM뿐) */
    reset_counts();
    end = wall_now() + PHASE_SEC;
    while (wall_now() < end)
        pause();
    report("1) 잠자기");

    /* 2) 유저 모드 계산 */
    reset_counts();
    end = wall_now() + PHASE_SEC;
    volatile unsigned long x = 0;
    while (wall_now() < end)
        for (int i = 0; i < 100000; i++)
            x += i;
    report("2) 유저 계산");

    /* 3) 커널 모드 작업: /dev/zero에서 64KB씩 읽기 = 커널이 메모리 채우는 일 */
    int fd = open("/dev/zero", O_RDONLY);
    if (fd == -1) { perror("open"); exit(EXIT_FAILURE); }
    static char buf[64 * 1024];
    reset_counts();
    end = wall_now() + PHASE_SEC;
    while (wall_now() < end)
        read(fd, buf, sizeof buf);
    report("3) 시스템 콜");
    close(fd);

    /* 타이머 끄기: it_value를 0으로 주면 꺼짐 */
    set_ticker(ITIMER_REAL, 0);
    set_ticker(ITIMER_VIRTUAL, 0);
    set_ticker(ITIMER_PROF, 0);
    return 0;
}
