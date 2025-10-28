#include <netinet/in.h> // structure for storing address information 
#include <stdio.h> 
#include <string.h>
#include <stdlib.h> 
#include <sys/socket.h> // for socket APIs 
#include <sys/types.h> 
#include <unistd.h>     // for close()
#include <signal.h>     // for signal handling
#include "list.h"

#define PORT 9001
#define ACK "ACK"

// global pointer for cleanup on SIGINT
list_t *mylist = NULL;
int servSockD, clientSocket;

// Graceful shutdown handler
void handle_sigint(int sig) {
    printf("\nCaught signal %d, cleaning up...\n", sig);
    if (mylist) list_free(mylist);
    if (clientSocket > 0) close(clientSocket);
    if (servSockD > 0) close(servSockD);
    printf("Server shutting down gracefully.\n");
    exit(0);
}

int main(int argc, char const* argv[]) 
{ 
    int n, val, idx;
    char buf[1024];
    char sbuf[1024];
    char* token;
    struct sockaddr_in servAddr; 

    // Register SIGINT handler
    signal(SIGINT, handle_sigint);

    // Create server socket 
    servSockD = socket(AF_INET, SOCK_STREAM, 0);
    if (servSockD < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    servAddr.sin_family = AF_INET; 
    servAddr.sin_port = htons(PORT); 
    servAddr.sin_addr.s_addr = INADDR_ANY; 

    // Bind socket to IP/Port
    if (bind(servSockD, (struct sockaddr*)&servAddr, sizeof(servAddr)) < 0) {
        perror("Bind failed");
        exit(1);
    }

    // Listen for connections 
    listen(servSockD, 1); 
    printf("Server listening on port %d...\n", PORT);

    // Accept client connection
    clientSocket = accept(servSockD, NULL, NULL); 
    printf("Client connected!\n");

    // Create Linked List
    mylist = list_alloc();

    while(1){
        // Receive message from client 
        n = recv(clientSocket, buf, sizeof(buf), 0);
        if (n <= 0) continue; // skip empty reads
        buf[n] = '\0';

        token = strtok(buf, " ");

        if(strcmp(token, "exit") == 0){
            list_free(mylist);
            close(clientSocket);
            close(servSockD);
            printf("Server exiting on client request...\n");
            exit(0);
        }

        else if(strcmp(token, "get_length") == 0){
            val = list_length(mylist);
            sprintf(sbuf, "Length = %d", val);
        }

        else if(strcmp(token, "add_front") == 0){
            token = strtok(NULL, " ");
            val = atoi(token);
            list_add_to_front(mylist, val);
            sprintf(sbuf, "%s%d", ACK, val);
        }

        else if(strcmp(token, "add_back") == 0){
            token = strtok(NULL, " ");
            val = atoi(token);
            list_add_to_back(mylist, val);
            sprintf(sbuf, "%s%d", ACK, val);
        }

        else if(strcmp(token, "add_position") == 0){
            token = strtok(NULL, " "); 
            idx = atoi(token);
            token = strtok(NULL, " "); 
            val = atoi(token);
            list_add_at_index(mylist, idx, val);
            sprintf(sbuf, "%s%d", ACK, val);
        }

        else if(strcmp(token, "remove_back") == 0){
            val = list_remove_from_back(mylist);
            sprintf(sbuf, "Removed %d", val);
        }

        else if(strcmp(token, "remove_front") == 0){
            val = list_remove_from_front(mylist);
            sprintf(sbuf, "Removed %d", val);
        }

        else if(strcmp(token, "remove_position") == 0){
            token = strtok(NULL, " ");
            idx = atoi(token);
            val = list_remove_at_index(mylist, idx);
            sprintf(sbuf, "Removed %d", val);
        }

        else if(strcmp(token, "get") == 0){
            token = strtok(NULL, " ");
            idx = atoi(token);
            val = list_get_elem_at(mylist, idx);
            sprintf(sbuf, "Value = %d", val);
        }

        else if(strcmp(token, "print") == 0){
            sprintf(sbuf, "%s", listToString(mylist));
        }

        else {
            sprintf(sbuf, "Unknown command");
        }

        // Send response to client 
        send(clientSocket, sbuf, strlen(sbuf) + 1, 0);
        memset(buf, '\0', sizeof(buf));
        memset(sbuf, '\0', sizeof(sbuf));
    }

    return 0; 
}
