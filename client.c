#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <errno.h>


int main(){
    int status;
    // Address Info
    struct sockaddr_storage serv_addr;
    socklen_t serv_addr_size;
    struct addrinfo hints, *res;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    if((status=getaddrinfo("localhost", "3490", &hints, &res)) == 0){
        printf("Successfully filled out address struct!\n");
    }else{
        fprintf(stderr, "getaddrinfo error: %s\n", gai_strerror(status));
        return 1;
    }

    int cli_socket = socket(res->ai_family, res->ai_socktype, 0);

    serv_addr_size = sizeof(serv_addr);

    if(connect(cli_socket,res->ai_addr, res->ai_addrlen) == 0){
        printf("Successfully connected to server!\n");
    }else{
        printf("Connect error:%s\n", strerror(errno));
    }

    freeaddrinfo(res);

    char buffer[500];
    if(recv(cli_socket, buffer, sizeof(buffer), 0) == -1){
        printf("Resv error:%s\n", strerror(errno));
    }else{
        printf("Incoming message...\n");
        printf("Server: %s\n", buffer);
    }

    close(cli_socket);
    
    return 0;
}