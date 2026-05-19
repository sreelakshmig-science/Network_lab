#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUFFER 1024

int main() {
    int client_socket;
    struct sockaddr_in server_addr;
    char buffer[MAX_BUFFER];

    // Create Socket
    if ((client_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Socket creation failed");
        exit(1);
    }

    // Configure Target Server Address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    // Convert IP text to binary form
    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        perror("Invalid address or address not supported");
        exit(1);
    }

    // Connect to Server
    if (connect(client_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("Connection failed");
        exit(1);
    }
    printf("Connected to server\n");

    // Chat Loop
    while(1) {
        // Send to Server
        printf("Client: ");
        fgets(buffer, MAX_BUFFER, stdin);
        send(client_socket, buffer, strlen(buffer), 0);

        memset(buffer, 0, MAX_BUFFER);

        // Receive from Server
        int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
        if (bytes_received <= 0) {
            printf("Server disconnected or error receiving message\n");
            break;
        }
        printf("Server: %s", buffer);
    }

    close(client_socket);
    return 0;
}