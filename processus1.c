#include<sys/wait.h>
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>

int main(int argc, char *argv[]){
    if(argc<3){
        printf("Usage:");
        return 1;
    }

    int n = atoi(argv[1]);

    for(int i=2 ; i<n ; i++){
        printf("Programme: %s\n", argv[i]);

        for(int j=0 ; j<n ; j++){
            pid_t pid = fork();

            if(pid == 0){
                execlp(argv[i], argv[i], NULL);
                perror("erreur");
                exit(1);
            }else if(pid<0){
                perror("erreur fork");
                exit(1);
            }
        }
    }
    while(wait(NULL)>0);
    return 0;
}