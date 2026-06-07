#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/socket.h>
#include<unistd.h>
#include<arpa/inet.h>

int main(){
    //creer socket
    int cli_sock = socket(AF_INET, SOCK_STREAM, 0);
    if(cli_sock<0){
        perror("Erreur");
        exit(1);
    }

    //addr serveur
    struct sockaddr_in srv_addr;
    srv_addr.sin_family = AF_INET;
    srv_addr.sin_port = htons(8080);
    srv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    //connect
    if(connect( cli_sock, (struct sockaddr*)&srv_addr, sizeof(srv_addr))<0){
        perror("erreur");
        exit(1);
    }

    //com ferm
    char buffer[1024];
    send(cli_sock, "Hello serveur", 13, 0);
    recv(cli_sock, buffer, 1024, 0);

    close(cli_sock);
}