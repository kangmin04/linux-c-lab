#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int main(){
    int apipe[2] = {0}; 
    char buf[BUFSIZ] = {'\0'}; 
    int len = 0, i = 0; 

    if(pipe(apipe) == -1){
        perror("pipe"); 
        exit(1); 
    }
    printf("Get a pipe! Its fd %d %d\n", apipe[0], apipe[1]); 

    while(fgets(buf, BUFSIZ, stdin)){
        len = strlen(buf); 

        if(write(apipe[1], buf, len) != len){
            perror("writing err"); 
            break; 
        }
        for(i = 0; i < len; i++){
            buf[i] = 'x'; 
        }

        len = read(apipe[0], buf, BUFSIZ); 
        if(len == -1){
            perror("read err"); 
            break; 
        }

        if(write(1, buf, len) != len){
            perror("writing err"); 
            break;    
        }

    }
    return 0; 
}