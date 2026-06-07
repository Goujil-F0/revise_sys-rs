#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/socket.h>
#include<unistd.h>
#include<arpa/inet.h>

int main(){
    int cli_sock=socket(AF_INET, SOCK_DGRAM, 0);
    if (cli_sock < 0) {
    perror("Erreur socket");
    exit(1);
    }

    //Config addr server
    struct sockaddr_in srv_addr;
    srv_addr.sin_family=AF_INET;
    srv_addr.sin_port = htons(8080);
    srv_addr.sin_addr.s_addr=inet_addr("127.0.0.1");

    //envoi recep
    char buffer[1024];
    char *msg = "salut server";

    sendto(cli_sock, msg, strlen(msg), 0, (struct sockaddr*)&srv_addr, sizeof(srv_addr));
    
    struct sockaddr_in srv_addr;
    socklen_t size = sizeof(srv_addr);
    int n = recvfrom(cli_sock, buffer, 1024, 0, (struct sockaddr*)&srv_addr, &size);
    buffer[n]='\0';
    printf("Reponse du serveur: %s\n", buffer);
    close(cli_sock);
}