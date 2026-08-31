#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <time.h>

int main(int argc, char *argv[]) {
    int sfd, cfd;
    struct addrinfo hints, *res;
    struct sockaddr_storage client_addr;
    socklen_t addr_len;
    char buf[1024];
    time_t now;

    if (argc != 2) {
        printf("Usage: %s <port>\n", argv[0]);
        return 1;
    }

    char *port = argv[1];

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    if (getaddrinfo(NULL, port, &hints, &res) != 0) {
        perror("getaddrinfo failed");
        return 1;
    }

    struct addrinfo *p;

    for (p = res; p != NULL; p = p->ai_next) {

        if (p->ai_family != AF_INET6)continue;
        
        sfd = socket(p->ai_family, p->ai_socktype, p->ai_protocol);

        if (sfd < 0) {
            continue;
        }

        int opt = 1;
        setsockopt(sfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

        if (bind(sfd, p->ai_addr, p->ai_addrlen) == 0) {
            break;
        }

        close(sfd);
    }

    if (p == NULL) {
        printf("bind failed\n");
        freeaddrinfo(res);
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

        while (1) {
            memset(buf, 0, sizeof(buf));

            int n = recv(cfd, buf, sizeof(buf) - 1, 0);

            if (n <= 0) {
                break;
            }

            now = time(NULL);
            printf("[%.*s] Server received: %s", 24, ctime(&now), buf);

            now = time(NULL);
            printf("[%.*s] Server sending: %s", 24, ctime(&now), buf);

            send(cfd, buf, n, 0);

            if (strncmp(buf, "BYE", 3) == 0) {
                break;
            }
        }

        close(cfd);
    }

    close(sfd);
    return 0;
}