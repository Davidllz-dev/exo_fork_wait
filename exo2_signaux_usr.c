#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>

static volatile sig_atomic_t counter = 0;

static void handler(int sig1){
    counter++;
    printf("Signal %d recu %d fois\n", sig1, counter);


}

int main(){

    struct sigaction sa;
    
    sa.sa_handler = handler;
    sigemptyset(&sa.sa_mask);
   


    if(sigaction(SIGUSR1, &sa, NULL) == -1){
        perror("sigaction");
        exit(EXIT_FAILURE);
    }
    pid_t pid = fork();
    if(pid < 0){
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if(pid == 0){
        for(int i = 0; i < 5; i++){
            kill(getppid(), SIGUSR1);
            sleep(1);
        }
        exit(EXIT_SUCCESS);
    }
    else{
        wait(NULL);
    }

    
    return 0;


}