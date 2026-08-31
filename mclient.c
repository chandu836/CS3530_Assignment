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
    char buf[1024];

    struct sockaddr_in6 addr;
    struct ipv6_mreq group;

    sockfd = socket(AF_INET6, SOCK_DGRAM, 0);

    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    memset(&addr, 0, sizeof(addr));

    addr.sin6_family = AF_INET6;
    addr.sin6_port = htons(PORT);
    addr.sin6_addr = in6addr_any;

    int reuse = 1;

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR,
                &reuse, sizeof(reuse)) < 0) {
        perror("setsockopt");
        close(sockfd);
        return 1;
    }


    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        close(sockfd);
        return 1;
    }

    memset(&group, 0, sizeof(group));

    inet_pton(AF_INET6, MULTICAST_ADDR, &group.ipv6mr_multiaddr);

    group.ipv6mr_interface = 2;

    if (setsockopt(sockfd, IPPROTO_IPV6, IPV6_JOIN_GROUP, &group, sizeof(group)) < 0) {
        perror("IPV6_JOIN_GROUP");
        close(sockfd);
        return 1;
    }

    printf("Joined IPv6 multicast group %s\n", MULTICAST_ADDR);
    printf("Waiting for messages...\n");

    while (1) {

        int n = recvfrom(sockfd, buf, sizeof(buf) - 1, 0, NULL, NULL);

        if (n < 0) {
            perror("recvfrom");
            break;
        }

        buf[n] = '\0';

        printf("Received: %s\n", buf);

        if (strcmp(buf, "BYE") == 0) {
            break;
        }
    }

    close(sockfd);

    return 0;
}