#include<sys/stat.h>
#include<stdlib.h>
#include<stdio.h>
#include<unistd.h>

int main (int argc, char *argv[]) {
    if(argc != 3) {
        fprintf(stderr, "Usage: %s <nom_fichier> <nom_grp>\n", argv[0]);
        return EXIT_FAILURE;
    }

    struct group *grp = getgrnam(argv[2]);
    if(!grp){
        fprintf(stderr,"Groupe introuvable");
        return EXIT_FAILURE;
    }

     struct stat buffer;
     if(stat(argv(1), &buffer)==-1){
        perror("buffer");
        return EXIT_FAILURE;
     }

     if(chown(argv[1], buffer.st_uid, grp->gid)==-1) {
        perror("chown");
        return EXIT_FAILURE;
     }
     printf("Groupe modifie avec succes\n");
     return EXIT_SUCCESS;

}