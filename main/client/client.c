#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define IPV4 AF_INET
#define TCP SOCK_STREAM
#define ANY_INTERFACE INADDR_ANY

#define BUFFER 1024
#define PORT 50

char msg[BUFFER];
int client_fd, status, valread;
struct sockaddr_in serv_addr;
char buffer[1024] = { 0 };
char IP[20];

void* listening(){
    while(strcmp(buffer, "#exit") != 0){
        memset(buffer, 0, BUFFER);
        valread = read(client_fd, buffer, BUFFER - 1);
        printf("\nserver: %s\n\n>", buffer);
        fflush(stdout);
    }

    return 0;
}


int main(void){
    system("clear");

    pthread_t listen_thread;

    printf("ip\n>");
    scanf("%s", IP);

    if((client_fd = socket(IPV4, TCP, 0)) < 0){
        perror("ERRORE: Failed to init socket");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = IPV4;
    serv_addr.sin_port = htons(PORT);

    if(inet_pton(IPV4, IP, &serv_addr.sin_addr) <= 0){
        perror("ERROR: Failed to init intet_pton");
        exit(EXIT_FAILURE);
    }

    if((status = connect(client_fd, (struct sockaddr*)&serv_addr, sizeof(serv_addr))) < 0){
        perror("ERRORE: Failed to init connect");
        exit(EXIT_FAILURE);
    }

    system("clear");

    pthread_create(&listen_thread, NULL, listening, NULL);

    printf("Connected to the server at\n%s:%d\n\n", IP, PORT);

    while(strcmp(msg, "#exit") != 0){
        printf("\n> ");
        scanf("%s", msg);
        send(client_fd, msg, strlen(msg), 0);
    }

    pthread_cancel(listen_thread);

    close(client_fd);    
    return 0;
}
