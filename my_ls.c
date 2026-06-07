#define _GNU_SOURCE;
#include<sys/syscall.h>
#include<sys/stat.h>
#include<unistd.h>
#include<fcntl.h>
#include<string.h>

void my_write(const char *s){
    write(1, s, strlen(s));
}

char Type(mode_t m){
    if(S_ISDIR(m)) return 'd';
    if(S_ISREG(m)) return '-';
    return '?';
}

void perms(mode_t m)
{
    char p[10];

    p[0] = (m & S_IRUSR) ? 'r' : '-';
    p[1] = (m & S_IWUSR) ? 'w' : '-';
    p[2] = (m & S_IXUSR) ? 'x' : '-';

    p[3] = (m & S_IRGRP) ? 'r' : '-';
    p[4] = (m & S_IWGRP) ? 'w' : '-';
    p[5] = (m & S_IXGRP) ? 'x' : '-';

    p[6] = (m & S_IROTH) ? 'r' : '-';
    p[7] = (m & S_IWOTH) ? 'w' : '-';
    p[8] = (m & S_IXOTH) ? 'x' : '-';

    p[9] = '\0';

    write(1, p, 9);
}

struct linux_dirents64{
    long ino;
    short reclen;
    char name[];
};

int main(int argc, char *argv[]){
    char buf[4096];
    int fd;
    long nread;

    fd=open(argv[1]?argv[1]:".", O_RDONLY|O_DIRECTORY);
    nread=syscall(SYS_getdents64, fd, buf, 4096);

    int pos=0;
    while(pos<nread){
        struct linux_dirents64 *d = (void *)(buf+pos);
        char *name=d->name;
        if(strcmp(name,".")&&strcmp(name,"..")){
            struct stat st;
            stat(name,&st);

            char t = Type(st.st_mode);
            write(1, t, 1);

            perms(st.st_mode);
            write(1, " ", 1);

            
        }
        pos+=d->reclen;

    }
    close(fd);
    return;
}

// int main(int argc, char *argv[])
// {
//     char buf[4096];
//     int fd;
//     long nread;

//     /* ouvrir dossier */
//     fd = open(argv[1] ? argv[1] : ".", O_RDONLY | O_DIRECTORY);

//     /* lire contenu */
//     nread = syscall(SYS_getdents64, fd, buf, 4096);

//     int pos = 0;

//     while (pos < nread)
//     {
//         struct linux_dirent64 *d = (void *)(buf + pos);

//         char *name = d->name;

//         /* ignorer . et .. */
//         if (strcmp(name, ".") && strcmp(name, ".."))
//         {
//             struct stat st;
//             stat(name, &st);

//             /* afficher type */
//             char t = type(st.st_mode);
//             write(1, &t, 1);

//             /* afficher permissions */
//             perms(st.st_mode);

//             write(1, " ", 1);

//             /* afficher nom */
//             my_write(name);
//             write(1, "\n", 1);
//         }

//         pos += d->reclen;
//     }

//     close(fd);
//     return 0;
// }