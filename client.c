#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER1_IP "172.31.81.149"
#define SERVER1_PORT 5001
#define BUFFER_SIZE 1024

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE] = {0};
    char filename[BUFFER_SIZE];

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER1_PORT);

    if (inet_pton(AF_INET, SERVER1_IP, &serv_addr.sin_addr) <= 0) {
        perror("Invalid address");
        return -1;
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Connection Failed");
        return -1;
    }

    printf("Enter filename: ");
    scanf("%s", filename);

    send(sock, filename, strlen(filename), 0);

    read(sock, buffer, BUFFER_SIZE);
    printf("Response from SERVER1:\n%s\n", buffer);

    close(sock);
    return 0;
}
