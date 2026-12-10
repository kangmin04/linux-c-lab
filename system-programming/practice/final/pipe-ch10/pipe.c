#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int ac, char* av[]){
    int thepipe[2]; 
    if(pipe(thepipe) == -1) exit(1); 
    
    printf("the pipe : %d %d", thepipe[0], thepipe[1]); 

    int pid; 
    if((pid = fork() ) == -1) exit(1); 

    if(pid > 0){    
        close(thepipe[1]);
        dup2(thepipe[0], 0); 
        close(thepipe[0]);
        execlp("sort", "sort", "-r",NULL); 
    }

    if(pid == 0){
        close(thepipe[0]); 
        dup2(thepipe[1], 1); 
        close(thepipe[1]);
        execlp("who", "who", NULL); 
    }
    return 0; 
}