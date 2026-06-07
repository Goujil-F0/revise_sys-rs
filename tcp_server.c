#include <stdio.h>      // Pour printf, perror
#include <stdlib.h>     // Pour exit, atoi
#include <string.h>     // Pour memset, strlen
#include <unistd.h>     // Pour close()
#include <arpa/inet.h>  // Pour sockaddr_in et inet_addr
#include <sys/socket.h> // Pour socket, bind, listen, accept, connect

int main(int argc, char *argv[]){
    // 1. Vérification du nombre d'arguments
    if (argc != 3) {
        fprintf(stderr, "Usage : %s <ip_serveur> <port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    //creer socket
    int srv_sock;
    if(srv_sock=socket(AF_INET, SOCK_STREAM, 0)<0){
        perror("erreur socket");
        exit(1);
    }
    
    //configurer adr
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    //bind(liaison)
    if(bind(srv_sock, (struct addrsock*)&addr, sizeof(addr))<0){
        perror("erreur bind");
        exit(1);
    }

    //listen(ecoute)
    if(listen(srv_sock, 5)<0){
        perror("erreur");
        exit(1);
    }
    

    //accept
    struct sockaddr_in client_addr;
    socklen_t size = sizeof(client_addr);
    int cli_sock;
    cli_sock=accept(srv_sock, (struct sockaddr*)&client_addr, &size);
    if(cli_sock<0){
        perror("erreur");
        exit(1);
    }
    
    //com et fermeture
    char buffer[1024];
    recv(cli_sock, buffer, 1024, 0);
    send(srv_sock, "Bonjour", 7, 0);

    close(cli_sock);
    close(srv_sock);
    



}
