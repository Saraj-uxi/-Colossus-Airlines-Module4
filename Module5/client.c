#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define MAX_SIZE 2048

int main(void) {
    int client;
    struct sockaddr_in server = {0};
    char filename[256];
    char buffer[MAX_SIZE + 1];
    ssize_t bytes;

    // Create socket
    client = socket(AF_INET, SOCK_STREAM, 0);

    if (client < 0) {
        perror("Socket failed");
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    // Ask for filename
    printf("Enter filename: ");

    if (fgets(filename, sizeof(filename), stdin) == NULL ||
        strchr(filename, '\n') == NULL) {
        printf("Error: Invalid filename.\n");
        close(client);
        return 1;
    }

    // Connect to server
    if (connect(client, (struct sockaddr *)&server,
                sizeof(server)) < 0) {
        perror("Connection failed");
        close(client);
        return 1;
    }

    printf("Connected to server successfully.\n");

    // Send filename
    size_t sent = 0;
    size_t length = strlen(filename);

    while (sent < length) {
        bytes = send(client, filename + sent,
                     length - sent, MSG_NOSIGNAL);

        if (bytes <= 0) {
            perror("Send failed");
            close(client);
            return 1;
        }

        sent += bytes;
    }

    // Receive server response
    printf("\nServer response:\n");

    while ((bytes = recv(client, buffer, MAX_SIZE, 0)) > 0) {
        buffer[bytes] = '\0';
        printf("%s", buffer);
    }

    if (bytes < 0)
        perror("Receive failed");

    printf("\n");

    close(client);
    return 0;
}