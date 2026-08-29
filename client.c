#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

int main(int argc, char *argv[]) {
    int sd, status;
    struct addrinfo hints, *res, *p;
    char buffer[1024];

    if (argc != 3) {
        printf("Usage: %s <hostname> <port>\n", argv[0]);
        return 1;
    }

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    status = getaddrinfo(argv[1], argv[2], &hints, &res);
    if (status != 0) {
        perror("getaddrinfo failed");
        return 1;
    }

    for (p = res; p != NULL; p = p->ai_next) {
        sd = socket(p->ai_family, p->ai_socktype, p->ai_protocol);
        if (sd < 0) {
            continue;
        }

        if (connect(sd, p->ai_addr, p->ai_addrlen) == 0) {
            break;
        }

        close(sd);
    }

    if (p == NULL) {
        printf("failed to connect\n");
        freeaddrinfo(res);
        return 1;
    }

    freeaddrinfo(res);

    char *msg = "hello echo server";
    printf("Sending: %s\n", msg);
    send(sd, msg, strlen(msg), 0);

    memset(buffer, 0, sizeof(buffer));
    int bytes = recv(sd, buffer, sizeof(buffer) - 1, 0);
    if (bytes > 0) {
        printf("Received: %s\n", buffer);
    }

    close(sd);
    return 0;
}
