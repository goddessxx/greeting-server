#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <errno.h>

int main(){
    // Variables for future functions
    int status;
    struct sockaddr_storage their_addr;
    socklen_t addr_size;
    // Address Info
    struct addrinfo hints, *res;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE; 

    if((status=getaddrinfo(NULL, "3490", &hints, &res)) == 0){
        printf("Successfully filled out address struct!\n");
    }else{
        fprintf(stderr, "getaddrinfo error: %s\n", gai_strerror(status));
        return 1;
    }

    // server socket 
    int serv_socket = socket(res->ai_family, res->ai_socktype, 0);

    if(bind(serv_socket,res->ai_addr,res->ai_addrlen) == -1){
        printf("Bind error:%s\n", strerror(errno));
    }else{
        printf("Successfully binded address to socket!\n");
    } 

    freeaddrinfo(res);
    
    if(listen(serv_socket, 10) == -1){
        printf("Listen error:%s\n", strerror(errno));
    }else{
        printf("Listening...\n");
    }

    // new socket fd 
    int conn_socket;
    addr_size = sizeof(their_addr);
    if((conn_socket=accept(serv_socket, (struct sockaddr *)&their_addr, &addr_size)) == -1){
        printf("Accept error:%s\n", strerror(errno));

    }else{
        printf("Successfully accepted call!\n");
    }
    // no longer accepting new calls
    close(serv_socket);

    char buffer[500];
    char *server_msg = "Welcome to my server!";
    int len = strlen(server_msg);
    if(send(conn_socket, server_msg, len, 0) == -1){
        printf("Send error:%s\n", strerror(errno));
    }else{
        printf("Message sent!\n");
    }

    // done communicating on this socket
    close(conn_socket);

    return 0;
}

