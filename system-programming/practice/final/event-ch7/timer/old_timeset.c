/*
 * old_timeset.c
 * setitimer(which, &new, &old) 의 세 번째 인자 old 가 무엇을 돌려주는지 보는 예제
 *
 *   old = "new로 바꾸기 직전"의 타이머 상태 (남은 시간 it_value + 반복 간격 it_interval)
 *   getitimer(which, &cur) = 바꾸지 않고 "지금" 상태만 조회
 *
 * 흐름
 *   [1] 5초 one-shot 타이머 설정  → old: 원래 꺼져 있었으니 전부 0
 *   [2] 2초 쉼 → getitimer       → 약 3초 남음
 *   [3] 0.3초 임시 티커로 교체   → old(saved): 약 3초 남은 one-shot 상태가 저장됨
 *   [4] 임시 티커 3번 울린 뒤 saved로 복구 → old: 임시 티커 상태
 *   [5] 원래 타이머가 남은 약 3초 뒤 발동
 */
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <time.h>
#include <sys/time.h>

static volatile sig_atomic_t ticks = 0;

void on_alarm(int signum)
{
    (void)signum;
    ticks++;            /* 핸들러에서는 카운트만, 출력은 main에서 */
}

void print_itimer(const char *label, const struct itimerval *t)
{
    printf("%s\n    it_value    = %ld.%06ld초 (다음 발동까지 남은 시간)\n"
           "    it_interval = %ld.%06ld초 (반복 간격, 0이면 한 번만)\n",
           label,
           (long)t->it_value.tv_sec, (long)t->it_value.tv_usec,
           (long)t->it_interval.tv_sec, (long)t->it_interval.tv_usec);
}

/* ms 단위로 ITIMER_REAL 설정, 바뀌기 전 상태는 *old 에 담아 줌 (old == NULL이면 버림) */
int set_timer(long value_ms, long interval_ms, struct itimerval *old)
{
    struct itimerval t;
    t.it_value.tv_sec     = value_ms / 1000;
    t.it_value.tv_usec    = (value_ms % 1000) * 1000;
    t.it_interval.tv_sec  = interval_ms / 1000;
    t.it_interval.tv_usec = (interval_ms % 1000) * 1000;
    return setitimer(ITIMER_REAL, &t, old);
}

int main(void)
{
    struct itimerval old, cur, saved;

    signal(SIGALRM, on_alarm);

    /* [1] */
    if (set_timer(5000, 0, &old) == -1) { perror("setitimer"); exit(EXIT_FAILURE); }
    print_itimer("[1] 5초 타이머 설정 직전 상태(old)", &old);

    /* [2] sleep()과 ITIMER_REAL을 섞는 건 POSIX상 보장이 없어서 nanosleep 사용 */
    struct timespec two = { 2, 0 };
    nanosleep(&two, NULL);
    getitimer(ITIMER_REAL, &cur);
    print_itimer("[2] 2초 뒤 getitimer (조회만)", &cur);

    /* [3] */
    set_timer(300, 300, &saved);
    print_itimer("[3] 0.3초 티커로 교체 직전 상태(saved)", &saved);

    while (ticks < 3)
        pause();
    printf("    -> 임시 티커 %d번 울림\n", (int)ticks);

    /* [4] 저장해 둔 상태로 되돌리기 */
    setitimer(ITIMER_REAL, &saved, &old);
    print_itimer("[4] saved로 복구하면서 받은 old (=임시 티커)", &old);

    /* [5] */
    ticks = 0;
    while (ticks == 0)
        pause();
    printf("[5] 원래 5초 타이머 발동! (교체돼 있던 0.9초는 계산에 안 들어감)\n");

    getitimer(ITIMER_REAL, &cur);
    print_itimer("[6] 발동 후 상태 (one-shot이라 꺼짐)", &cur);
    return 0;
}
