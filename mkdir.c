#include<sys/stat.h>
#include<sys/types.h>
#include<unistd.h>
#include<string.h>
#include<stdio.h>
#include<stdlib.h>
#include<errno.h>

int main(int argc, char *argv[]){
    if(argc != 2){
        printf("Usage: %s <nom_dossier>\n", argv[0]);
        return 1;
    }

    char *dirname = argv[1];
    struct stat st;

    if(stat(dirname, &st)==0){
        printf("dossier existe deja\n");
        return 1;
    }

    if(mkdir(dirname, 0755)==0){
        printf("succes: dossier %s cree\n", dirname);
    }else{
        printf("erreur lors de la creation %s", strerror(errno));
        return 1;
    }
    return 0;
}