#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MULTICAST_ADDR "ff02::1234"
#define PORT 12345

int main() {

    int sockfd;
    char msg[1024];

    struct sockaddr_in6 addr;

    sockfd = socket(AF_INET6, SOCK_DGRAM, 0);

    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    memset(&addr, 0, sizeof(addr));

    addr.sin6_family = AF_INET6;
    addr.sin6_port = htons(PORT);

    inet_pton(AF_INET6, MULTICAST_ADDR, &addr.sin6_addr);

    addr.sin6_scope_id = 2;

    while (1) {

        printf("Enter message: ");
        fgets(msg, sizeof(msg), stdin);

        if (sendto(sockfd, msg, strlen(msg), 0,
                   (struct sockaddr *)&addr, sizeof(addr)) < 0) {
            perror("sendto");
            break;
        }

        if (strncmp(msg, "BYE", 3) == 0) {
            break;
        }
    }

    close(sockfd);

    return 0;
}