#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <time.h>

int main(int argc, char *argv[]) {
    int sfd, status;
    struct addrinfo hints, *res, *p;
    char buf[1024];
    char msg[1024];

    if (argc != 3) {
        printf("Usage: %s <hostname> <port>\n", argv[0]);
        return 1;
    }

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    status = getaddrinfo(argv[1], argv[2], &hints, &res);
    if (status != 0) {
        fprintf(stderr, "getaddrinfo error: %s\n", gai_strerror(status));
        return 1;
    }

    for (p = res; p != NULL; p = p->ai_next) {
        sfd = socket(p->ai_family, p->ai_socktype, p->ai_protocol);
        if (sfd < 0) {
            continue;
        }

        if (connect(sfd, p->ai_addr, p->ai_addrlen) == 0) {
            break;
        }

        close(sfd);
    }

    if (p == NULL) {
        printf("could not connect to %s\n", argv[1]);
        freeaddrinfo(res);
        return 1;
    }

    freeaddrinfo(res);

    time_t now;
    while (1) {
        printf("Enter message: ");
        fgets(msg, sizeof(msg), stdin);

        now = time(NULL);
        printf("[%.*s] Client sending: %s", 24, ctime(&now), msg);

        send(sfd, msg, strlen(msg), 0);

        memset(buf, 0, sizeof(buf));

        int bytes = recv(sfd, buf, sizeof(buf) - 1, 0);

        if (bytes > 0) {
            now = time(NULL);
            printf("[%.*s] Client received: %s", 24, ctime(&now), buf);
        }

        if (strncmp(msg, "BYE", 3) == 0) {
            break;
        }
    }

    close(sfd);
    return 0;
}