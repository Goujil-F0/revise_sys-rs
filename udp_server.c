#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/socket.h>
#include<unistd.h>
#include<arpa/inet.h>

int main(){
    //creer socket
    int srv_sock=socket(AF_INET, SOCK_DGRAM, 0);
    if (srv_sock < 0) {
    perror("Erreur socket");
    exit(1);
    }

    //config addr
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;
    
    //bind
    if(bind(srv_sock, (struct sockaddr*)&addr, sizeof(addr))<0){
        perror("Erreur bind");
        exit(1);
    }
    //
    char buffer[1024];
    struct sockaddr_in client_addr;
    socklen_t size = sizeof(client_addr);
    int n= recvfrom(srv_sock, buffer, 1024, 0, (struct sockaddr*)&client_addr, size);
    buffer[n]='\0';
    printf("Message recu de: %s\n", inet_ntoa(client_addr.sin_addr));

    char *msg="hy";
    sendto(srv_sock, msg, strlen(msg), 0, (struct sockaddr*)&client_addr, size);

    close(srv_sock);


}