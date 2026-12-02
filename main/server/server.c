#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define IPV4 AF_INET
#define TCP SOCK_STREAM
#define ANY_INTERFACE INADDR_ANY

#define PORT 50
#define BUFFER 1024

char msg[BUFFER];
int server_fd, new_socket;
ssize_t valread;
struct sockaddr_in address;
socklen_t addrlen = sizeof(address);
int opt = 1;
char buffer[BUFFER] = { 0 };

void* listening(){
    while(strcmp(buffer, "#exit") != 0){
        memset(buffer, 0, BUFFER);
        valread = read(new_socket, buffer, BUFFER - 1);
        printf("\nclient: %s\n\n>", buffer);
        fflush(stdout);
    }

    return 0;
} 

int main(void){
    system("clear");

    pthread_t listen_thread;

    printf("Listening on Any interface with port:\n%d\n", PORT);
    fflush(stdout);

    if((server_fd = socket(IPV4, TCP, 0)) < 0){
        perror("ERRORE: socket not initie");
        exit(EXIT_FAILURE);
    }

    if(setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))){
        perror("ERRORE: Failed to initie setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = IPV4;
    address.sin_addr.s_addr = ANY_INTERFACE;
    address.sin_port = htons(PORT);

    if(bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0){
        perror("ERRORE: Failed to init bind");
        exit(EXIT_FAILURE);
    }

    if(listen(server_fd, 3) < 0){
        perror("ERRORE: Failed to init listen");
        exit(EXIT_FAILURE);
    }

    if((new_socket = accept(server_fd, (struct sockaddr*)&address, &addrlen)) < 0){
        perror("ERROR: Failed to accept new socket");
        exit(EXIT_FAILURE);
    }

    pthread_create(&listen_thread, NULL, listening, NULL);

    if(getpeername(server_fd, (struct sockaddr*)&address, &addrlen) == -1){
        perror("Failed to get hostname");
    } else{
        char *client_ip_addresse = inet_ntoa(address.sin_addr);
        printf("connected to %s\n", client_ip_addresse);
    }

    while(strcmp(msg, "#exit") != 0){
        printf("\n>");
        scanf("%s", msg);
        send(new_socket, msg, strlen(msg), 0);
    }

    pthread_cancel(listen_thread);

    close(new_socket);
    close(server_fd);
}
