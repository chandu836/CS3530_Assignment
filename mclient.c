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
//     char buf[1024];

//     struct sockaddr_in6 addr;
//     struct ipv6_mreq group;

//     sockfd = socket(AF_INET6, SOCK_DGRAM, 0);

//     if (sockfd < 0) {
//         perror("socket");
//         return 1;
//     }

//     memset(&addr, 0, sizeof(addr));

//     addr.sin6_family = AF_INET6;
//     addr.sin6_port = htons(PORT);
//     addr.sin6_addr = in6addr_any;

//     int reuse = 1;

//     if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR,
//                 &reuse, sizeof(reuse)) < 0) {
//         perror("setsockopt");
//         close(sockfd);
//         return 1;
//     }


//     if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
//         perror("bind");
//         close(sockfd);
//         return 1;
//     }

//     memset(&group, 0, sizeof(group));

//     inet_pton(AF_INET6, MULTICAST_ADDR, &group.ipv6mr_multiaddr);

//     group.ipv6mr_interface = 2;

//     if (setsockopt(sockfd, IPPROTO_IPV6, IPV6_JOIN_GROUP, &group, sizeof(group)) < 0) {
//         perror("IPV6_JOIN_GROUP");
//         close(sockfd);
//         return 1;
//     }

//     printf("Joined IPv6 multicast group %s\n", MULTICAST_ADDR);
//     printf("Waiting for messages...\n");

//     while (1) {

//         int n = recvfrom(sockfd, buf, sizeof(buf) - 1, 0, NULL, NULL);

//         if (n < 0) {
//             perror("recvfrom");
//             break;
//         }

//         buf[n] = '\0';

//         printf("Received: %s\n", buf);

//         if (strcmp(buf, "BYE") == 0) {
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
#include <sys/select.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <time.h>

#define MCAST_ADDR "ff02::1234"
#define BUF_SIZE 1024

static void log_time(void) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm);
    printf("[%s] ", buf);
}

int main(int argc, char *argv[]) {
    int fd;
    int reuse = 1;
    struct sockaddr_in6 addr;
    struct ipv6_mreq mreq;
    fd_set fds;
    struct timeval tv;
    int res;
    char buf[BUF_SIZE];

    if (argc < 2) {
        fprintf(stderr, "usage: %s <port>\n", argv[0]);
        return 1;
    }

    fd = socket(AF_INET6, SOCK_DGRAM, 0);
    if (fd < 0) {
        perror("socket error");
        return 1;
    }

    if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
        perror("setsockopt reuse error");
        close(fd);
        return 1;
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin6_family = AF_INET6;
    addr.sin6_port = htons(atoi(argv[1]));
    addr.sin6_addr = in6addr_any;

    if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind error");
        close(fd);
        return 1;
    }

    memset(&mreq, 0, sizeof(mreq));
    inet_pton(AF_INET6, MCAST_ADDR, &mreq.ipv6mr_multiaddr);
    
    // Bind to local loopback interface index for macOS testing
    mreq.ipv6mr_interface = if_nametoindex("lo0"); 
    if (mreq.ipv6mr_interface == 0) {
        mreq.ipv6mr_interface = if_nametoindex("en0");
    }

    if (setsockopt(fd, IPPROTO_IPV6, IPV6_JOIN_GROUP, &mreq, sizeof(mreq)) < 0) {
        perror("join group error");
        close(fd);
        return 1;
    }

    log_time();
    printf("joined [%s] port %s, waiting for data via select()...\n", MCAST_ADDR, argv[1]);

    while (1) {
        FD_ZERO(&fds);
        FD_SET(fd, &fds);

        tv.tv_sec = 15;
        tv.tv_usec = 0;

        res = select(fd + 1, &fds, NULL, NULL, &tv);

        if (res < 0) {
            perror("select failure");
            break;
        }

        if (res == 0) {
            log_time();
            printf("select timeout: no traffic received within 15 seconds\n");
            continue;
        }

        if (FD_ISSET(fd, &fds)) {
            memset(buf, 0, sizeof(buf));

            int n = recv(fd, buf, sizeof(buf) - 1, 0);

            if (n > 0) {
                buf[n] = '\0';

                log_time();
                printf("received multicast msg: %s\n", buf);

                if (strcmp(buf, "BYE") == 0)
                    break;
            }
        }
    }

    close(fd);
    return 0;
}