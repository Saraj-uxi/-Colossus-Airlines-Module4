#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <fcntl.h>

#define PORT 8080
#define MAX_SIZE 2048

volatile sig_atomic_t running = 1;

// Handle Ctrl+C and termination requests
void stopServer(int sig) {
    (void)sig;
    running = 0;
}

// Send the entire response
void sendResponse(int client, const char *message) {
    size_t remaining = strlen(message);

    while (remaining > 0 && running) {
        ssize_t sent = send(client, message, remaining, MSG_NOSIGNAL);

        if (sent <= 0)
            return;

        message += sent;
        remaining -= sent;
    }
}

// Handle a client's file request
void handleClient(int client) {
    char filename[256] = {0};
    char content[MAX_SIZE + 1];
    int length = 0;
    char ch;

    // Receive the filename
    while (running && length < 255) {
        if (recv(client, &ch, 1, 0) != 1) {
            sendResponse(client, "Error: Invalid filename.\n");
            return;
        }

        if (ch == '\n')
            break;

        if (ch == '\0') {
            sendResponse(client, "Error: Invalid filename.\n");
            return;
        }

        filename[length++] = ch;
    }

    if (!running)
        return;

    printf("Requested file: %s\n", filename);

    // Check for invalid filenames
    if (length == 0 || length == 255 ||
        filename[0] == '.' ||
        strpbrk(filename, "/\\:*?\"<>|\r") != NULL) {
        sendResponse(client, "Error: Invalid filename.\n");
        return;
    }

    // Open the requested file
    int fd = open(filename, O_RDONLY | O_NOFOLLOW | O_NONBLOCK);

    if (fd < 0) {
        if (errno == ENOENT)
            sendResponse(client, "Error: File not found.\n");
        else
            sendResponse(client, "Error: Cannot open file.\n");
        return;
    }

    struct stat info;

    if (fstat(fd, &info) != 0 || !S_ISREG(info.st_mode)) {
        sendResponse(client, "Error: Invalid file.\n");
        close(fd);
        return;
    }

    // Check the file size
    if (info.st_size > MAX_SIZE) {
        sendResponse(client,
            "Error: File exceeds 2048 characters.\n");
        close(fd);
        return;
    }

    FILE *file = fdopen(fd, "r");

    if (file == NULL) {
        close(fd);
        sendResponse(client, "Error: Cannot read file.\n");
        return;
    }

    size_t bytes = fread(content, 1, sizeof(content), file);

    if (ferror(file)) {
        fclose(file);
        sendResponse(client, "Error: Cannot read file.\n");
        return;
    }

    fclose(file);

    if (bytes > MAX_SIZE) {
        sendResponse(client,
            "Error: File exceeds 2048 characters.\n");
        return;
    }

    // Only accept plain ASCII text
    for (size_t i = 0; i < bytes; i++) {
        unsigned char c = content[i];

        if ((c < 32 && c != '\n' && c != '\r' && c != '\t')
            || c > 126) {
            sendResponse(client, "Error: Not a text file.\n");
            return;
        }
    }

    content[bytes] = '\0';

    if (bytes == 0)
        sendResponse(client, "File is empty.\n");
    else
        sendResponse(client, content);

    printf("File processed successfully.\n");
}

int main(void) {
    int server, client;
    struct sockaddr_in address = {0};

    // Bonus feature: graceful shutdown
    struct sigaction action = {0};
    action.sa_handler = stopServer;
    sigemptyset(&action.sa_mask);

    sigaction(SIGINT, &action, NULL);
    sigaction(SIGTERM, &action, NULL);

    // Create TCP socket
    server = socket(AF_INET, SOCK_STREAM, 0);

    if (server < 0) {
        perror("Socket failed");
        return 1;
    }

    int option = 1;

    setsockopt(server, SOL_SOCKET, SO_REUSEADDR,
               &option, sizeof(option));

    address.sin_family = AF_INET;
    address.sin_port = htons(PORT);
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    // Bind the socket
    if (bind(server, (struct sockaddr *)&address,
             sizeof(address)) < 0) {
        perror("Bind failed");
        close(server);
        return 1;
    }

    // Listen for connections
    if (listen(server, 5) < 0) {
        perror("Listen failed");
        close(server);
        return 1;
    }

    printf("Server running on port %d\n", PORT);
    printf("Waiting for client requests...\n");
    printf("Press Ctrl+C to stop the server.\n");

    struct timeval timeout = {1, 0};
    setsockopt(server, SOL_SOCKET, SO_RCVTIMEO,
               &timeout, sizeof(timeout));

    while (running) {
        client = accept(server, NULL, NULL);

        if (client < 0) {
            if (errno == EINTR || errno == EAGAIN ||
                errno == EWOULDBLOCK)
                continue;

            perror("Connection failed");
            break;
        }

        printf("\nClient connected.\n");

        struct timeval clientTimeout = {10, 0};

        setsockopt(client, SOL_SOCKET, SO_RCVTIMEO,
                   &clientTimeout, sizeof(clientTimeout));

        handleClient(client);

        close(client);
        printf("Client disconnected.\n");
    }

    close(server);
    printf("\nServer shut down gracefully.\n");

    return 0;
}