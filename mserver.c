// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <unistd.h>
// #include <arpa/inet.h>
// #include <sys/types.h>
// #include <sys/socket.h>
// #include <netinet/in.h>

// #define MULTICAST_ADDR "ff02::1234"
// #define PORT 12345

// int main() {

//     int sockfd;
//     char msg[1024];

//     struct sockaddr_in6 addr;

//     sockfd = socket(AF_INET6, SOCK_DGRAM, 0);

//     if (sockfd < 0) {
//         perror("socket");
//         return 1;
//     }

//     memset(&addr, 0, sizeof(addr));

//     addr.sin6_family = AF_INET6;
//     addr.sin6_port = htons(PORT);

//     inet_pton(AF_INET6, MULTICAST_ADDR, &addr.sin6_addr);

//     addr.sin6_scope_id = 2;

//     while (1) {

//         printf("Enter message: ");
//         fgets(msg, sizeof(msg), stdin);

//         if (sendto(sockfd, msg, strlen(msg), 0,
//                    (struct sockaddr *)&addr, sizeof(addr)) < 0) {
//             perror("sendto");
//             break;
//         }

//         if (strncmp(msg, "BYE", 3) == 0) {
//             break;
//         }
//     }

//     close(sockfd);

//     return 0;
// }

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <time.h>

#define MCAST_ADDR "ff02::1234"

static void log_time(void) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm);
    printf("[%s] ", buf);
}

int main(int argc, char *argv[]) {
    int fd;
    int hops = 255;
    struct sockaddr_in6 dest;

    if (argc != 2) {
        fprintf(stderr, "usage: %s <port>\n", argv[0]);
        return 1;
    }

    fd = socket(AF_INET6, SOCK_DGRAM, 0);
    if (fd < 0) {
        perror("socket error");
        return 1;
    }

    // Set interface for outgoing multicast
    unsigned int ifindex = if_nametoindex("lo0");
    if (ifindex == 0) ifindex = if_nametoindex("en0");
    setsockopt(fd, IPPROTO_IPV6, IPV6_MULTICAST_IF, &ifindex, sizeof(ifindex));

    if (setsockopt(fd, IPPROTO_IPV6, IPV6_MULTICAST_HOPS, &hops, sizeof(hops)) < 0) {
        perror("setsockopt hops error");
        close(fd);
        return 1;
    }

    memset(&dest, 0, sizeof(dest));
    dest.sin6_family = AF_INET6;
    dest.sin6_port = htons(atoi(argv[1]));
    inet_pton(AF_INET6, MCAST_ADDR, &dest.sin6_addr);
    dest.sin6_scope_id = ifindex;

    char msg[1024];

    while (1) {
        printf("Enter message: ");
        fflush(stdout);

        if (fgets(msg, sizeof(msg), stdin) == NULL)
            break;

        log_time();
        printf("sending multicast to [%s]:%s -> %s",
            MCAST_ADDR, argv[1], msg);

        if (sendto(fd, msg, strlen(msg), 0,
                (struct sockaddr *)&dest, sizeof(dest)) < 0) {
            perror("sendto error");
            break;
        }

        log_time();
        printf("sent successfully\n");

        if (strncmp(msg, "BYE", 3) == 0)
            break;
    }

    close(fd);
    return 0;
}