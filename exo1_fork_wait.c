#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h> 

int main(){

    pid_t pid;
    int status;
    printf("PID du processus parent: %d\n", getpid());

    if(pid < 0){
        perror("erreur fork");
        exit(EXIT_FAILURE);
    }

    if(pid == 0){
        printf("je suis le fils, PID = %d PPID  (c'est mon perè)\n", getpid());
        exit(42);
    }
    
    else{
        printf("je suis le pere, PID : %d\n", getpid());
        printf("j'ai cree un fils avec PID : %d\n", pid);
    
    } 
    waitpid(pid, &status, 0);
    printf("le fils %d s'est termine\n", pid);
    WIFEXITED(status);
    printf("code de retour du fils : %d\n", WEXITSTATUS(status));

return 0;
}