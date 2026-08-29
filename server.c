#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

#define PORT "12345"

int main() {
    int server_fd, new_fd;
    struct addrinfo hints, *res;
    struct sockaddr_storage client_addr;
    socklen_t addr_size;
    char buf[1024];

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    if (getaddrinfo(NULL, PORT, &hints, &res) != 0) {
        perror("getaddrinfo");
        exit(1);
    }

    server_fd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (server_fd < 0) {
        perror("socket error");
        exit(1);
    }

    if (bind(server_fd, res->ai_addr, res->ai_addrlen) < 0) {
        perror("bind failed");
        exit(1);
    }

    freeaddrinfo(res);

    if (listen(server_fd, 5) < 0) {
        perror("listen error");
        exit(1);
    }

    printf("Server listening on port %s...\n", PORT);

    while (1) {
        addr_size = sizeof(client_addr);
        new_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_size);
        if (new_fd < 0) {
            perror("accept");
            continue;
        }

        memset(buf, 0, sizeof(buf));
        int n = recv(new_fd, buf, sizeof(buf) - 1, 0);
        if (n > 0) {
            printf("Got message: %s\n", buf);
            send(new_fd, buf, n, 0);
        }

        close(new_fd);
    }

    close(server_fd);
    return 0;
}
