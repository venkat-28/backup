#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>

// This flag is changed by the signal handler to signal the main loop to exit
volatile sig_atomic_t keep_running = 1;

#define BUFFER_SIZE 4096

// The signal handler for SIGTERM and SIGINT
void term_handler(int signum) {
    keep_running = 0;
}

void usage(const char *prog_name) {
    fprintf(stderr, "Usage: %s <named_pipe_path> <udp_ip> <udp_port>\n", prog_name);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        usage(argv[0]);
    }

    // Register our signal handler for graceful termination
    signal(SIGTERM, term_handler);
    signal(SIGINT, term_handler);

    const char *pipe_path = argv[1];
    const char *udp_ip_str = argv[2];
    int udp_port = atoi(argv[3]);

    if (udp_port <= 0 || udp_port > 65535) {
        fprintf(stderr, "Invalid UDP port: %d\n", udp_port);
        usage(argv[0]);
    }

    int pipe_fd;
    int sockfd;
    struct sockaddr_in dest_addr;
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&dest_addr, 0, sizeof(dest_addr));
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_port = htons(udp_port);

    if (inet_pton(AF_INET, udp_ip_str, &dest_addr.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        exit(EXIT_FAILURE);
    }

    pipe_fd = open(pipe_path, O_RDONLY);
    if (pipe_fd < 0) {
        perror("Failed to open named pipe for reading");
        exit(EXIT_FAILURE);
    }

    // The main loop now checks the keep_running flag
    while (keep_running) {
        // BUFFER_SIZE is 4096 to handle bursts efficiently
        bytes_read = read(pipe_fd, buffer, BUFFER_SIZE);

        if (bytes_read > 0) {
            // Data read successfully, send it over UDP
            if (sendto(sockfd, buffer, bytes_read, 0, (const struct sockaddr *)&dest_addr, sizeof(dest_addr)) < 0) {
                perror("sendto failed");
                break; // Exit on send error
            }
            // NO usleep here. read() will naturally block if no data is available.
        } else if (bytes_read == 0) {
            // End of File: The writer closed the pipe. This is a clean exit.
            break;
        } else { // bytes_read < 0
            // A read error occurred
            if (errno == EINTR) {
                continue;
            }
            perror("Error reading from named pipe");
            break;
        }
    }

    // Cleanup and exit
    usleep(500000); // Allow a moment for the last packet to be sent
    close(pipe_fd);
    close(sockfd);

    return 0; // Return 0 for a normal, successful exit
}
