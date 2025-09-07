#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT1 5001
#define SERVER2_IP "172.31.122.106"
#define SERVER2_PORT 5002
#define BUFFER_SIZE 1024

// function to request file from SERVER2
void request_from_server2(const char *filename, char *response) {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE] = {0};

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        strcpy(response, "FILE_NOT_FOUND");
        return;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER2_PORT);

    if (inet_pton(AF_INET, SERVER2_IP, &serv_addr.sin_addr) <= 0) {
        strcpy(response, "FILE_NOT_FOUND");
        return;
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        strcpy(response, "FILE_NOT_FOUND");
        close(sock);
        return;
    }

    send(sock, filename, strlen(filename), 0);
    read(sock, buffer, BUFFER_SIZE);
    close(sock);

    strcpy(response, buffer);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT1);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("SERVER1 listening on port %d...\n", PORT1);

    while (1) {
        new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        if (new_socket < 0) {
            perror("accept");
            continue;
        }

        memset(buffer, 0, BUFFER_SIZE);
        read(new_socket, buffer, BUFFER_SIZE);

        printf("SERVER1 received request for file: %s\n", buffer);

        // check local file
        char local_data[BUFFER_SIZE] = {0};
        FILE *fp = fopen(buffer, "r");
        if (fp) {
            fread(local_data, 1, BUFFER_SIZE, fp);
            fclose(fp);
        } else {
            strcpy(local_data, "FILE_NOT_FOUND");
        }

        // request from SERVER2
        char s2_data[BUFFER_SIZE] = {0};
        request_from_server2(buffer, s2_data);

        char final_response[BUFFER_SIZE * 2] = {0};

        if (strcmp(local_data, "FILE_NOT_FOUND") == 0 && strcmp(s2_data, "FILE_NOT_FOUND") == 0) {
            strcpy(final_response, "File Not Found");
        } else if (strcmp(local_data, "FILE_NOT_FOUND") != 0 && strcmp(s2_data, "FILE_NOT_FOUND") == 0) {
            sprintf(final_response, "%s", local_data);
        } else if (strcmp(local_data, "FILE_NOT_FOUND") == 0 && strcmp(s2_data, "FILE_NOT_FOUND") != 0) {
            sprintf(final_response, "%s", s2_data);
        } else {
            if (strcmp(local_data, s2_data) == 0) {
                sprintf(final_response, "%s", local_data);
            } else {
                sprintf(final_response, "VERSION1:\n%s\n\nVERSION2:\n%s", local_data, s2_data);
            }
        }

        send(new_socket, final_response, strlen(final_response), 0);
        close(new_socket);
    }

    return 0;
}
