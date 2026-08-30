#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

int main(int argc, char *argv[]) {
    int sfd, cfd;
    struct addrinfo hints, *res;
    struct sockaddr_storage client_addr;
    socklen_t addr_len;
    char buf[1024];
    char *port = "12345";

    if (argc >= 2) {
        port = argv[1];
    }

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    if (getaddrinfo(NULL, port, &hints, &res) != 0) {
        perror("getaddrinfo failed");
        return 1;
    }

    sfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (sfd < 0) {
        perror("socket failed");
        return 1;
    }

    int opt = 1;
    setsockopt(sfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    if (bind(sfd, res->ai_addr, res->ai_addrlen) < 0) {
        perror("bind failed");
        return 1;
    }

    freeaddrinfo(res);

    if (listen(sfd, 5) < 0) {
        perror("listen failed");
        return 1;
    }

    printf("server up and listening on port %s...\n", port);

    while (1) {
        addr_len = sizeof(client_addr);
        cfd = accept(sfd, (struct sockaddr *)&client_addr, &addr_len);
        if (cfd < 0) {
            perror("accept error");
            continue;
        }

        memset(buf, 0, sizeof(buf));
        int n = recv(cfd, buf, sizeof(buf) - 1, 0);
        if (n > 0) {
            printf("received: %s\n", buf);
            send(cfd, buf, n, 0);
        }

        close(cfd);
    }

    close(sfd);
    return 0;
}