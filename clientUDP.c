#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sockfd;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in servaddr;

    // Membuat socket UDP
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("Gagal membuat socket");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));

    // Konfigurasi alamat server (localhost)
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0) {
        perror("Alamat tidak valid");
        exit(EXIT_FAILURE);
    }

    socklen_t len = sizeof(servaddr);

    printf("Terhubung ke server UDP.\n");
    printf("Ketik 'exit' untuk keluar.\n");

    while (1) {
        printf("Masukkan pesan: ");
        if (fgets(buffer, BUFFER_SIZE, stdin) == NULL) break;
        buffer[strcspn(buffer, "\n")] = 0;

        sendto(sockfd, buffer, strlen(buffer), MSG_CONFIRM,
               (const struct sockaddr *)&servaddr, len);

        if (strcmp(buffer, "exit") == 0) {
            printf("Keluar...\n");
            break;
        }

        int n = recvfrom(sockfd, buffer, BUFFER_SIZE - 1, MSG_WAITALL,
                         (struct sockaddr *)&servaddr, &len);
        if (n < 0) {
            perror("Gagal recvfrom");
            break;
        }
        buffer[n] = '\0';
        printf("Server: %s\n", buffer);
    }

    close(sockfd);
    return 0;
}
