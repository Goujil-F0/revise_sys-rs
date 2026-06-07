#include<sys/stat.h>
#include<stdlib.h>
#include<stdio.h>
#include<unistd.h>

int main(int argc, char *argv[]) {
    if(argc != 2){
        fprintf(stderr,"Usage:");
        return EXIT_FAILURE;
    }
    if(unlink(argv[1])==-1){
        perror("unlink");
        retun EXIT_FAILURE;
    }
     printf("Fichier supprimé avec succès\n"); 
   return EXIT_SUCCESS; 
}