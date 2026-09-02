#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <time.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

int main(int argc, char *argv[]) {
    int sfd, status;
    SSL_CTX *ctx;
    SSL *ssl;
    struct addrinfo hints, *res, *p;
    char buf[1024];
    char msg[1024];

    if (argc != 3) {
        printf("Usage: %s <hostname> <port>\n", argv[0]);
        return 1;
    }

    SSL_library_init();
    SSL_load_error_strings();
    OpenSSL_add_ssl_algorithms();

    const SSL_METHOD *method = TLS_client_method();

    ctx = SSL_CTX_new(method);

    if (ctx == NULL) {
        ERR_print_errors_fp(stderr);
        return 1;
    }

    if (SSL_CTX_load_verify_locations(ctx, "ca.crt", NULL) <= 0) {
        ERR_print_errors_fp(stderr);
        SSL_CTX_free(ctx);
        return 1;
    }

    SSL_CTX_set_verify(ctx, SSL_VERIFY_PEER, NULL);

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

    ssl = SSL_new(ctx);

    if (ssl == NULL) {
        ERR_print_errors_fp(stderr);
        close(sfd);
        SSL_CTX_free(ctx);
        return 1;
    }

    SSL_set_fd(ssl, sfd);

    if (SSL_connect(ssl) <= 0) {
        ERR_print_errors_fp(stderr);
        SSL_free(ssl);
        close(sfd);
        SSL_CTX_free(ctx);
        return 1;
    }

    if (SSL_get_verify_result(ssl) != X509_V_OK) {
        fprintf(stderr, "Certificate verification failed\n");
        SSL_free(ssl);
        close(sfd);
        SSL_CTX_free(ctx);
        return 1;
    }

    printf("TLS connection established: %s\n", SSL_get_version(ssl));
    printf("Cipher: %s\n", SSL_get_cipher(ssl));
    printf("Certificate verification: OK\n");

    time_t now;

    while (1) {
        printf("Enter message: ");
        fgets(msg, sizeof(msg), stdin);

        now = time(NULL);
        printf("[%.*s] Client sending: %s", 24, ctime(&now), msg);

        SSL_write(ssl, msg, strlen(msg));

        memset(buf, 0, sizeof(buf));

        int bytes = SSL_read(ssl, buf, sizeof(buf) - 1);

        if (bytes > 0) {
            now = time(NULL);
            printf("[%.*s] Client received: %s", 24, ctime(&now), buf);
        }

        if (strncmp(msg, "BYE", 3) == 0) {
            break;
        }
    }

    SSL_shutdown(ssl);
    SSL_free(ssl);
    SSL_CTX_free(ctx);
    close(sfd);
    return 0;
}