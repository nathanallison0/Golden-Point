#include <network.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <signal.h>
#include <platform.h>
#include <string.h>
#include <unistd.h>
#if PLATFORM_WINDOWS
#include <winsock2.h>
#endif

static volatile sig_atomic_t running = 1;

static void handle_signal(int sig) {
    (void) sig;
    puts("Echo server received interrupt");
    running = 0;
}

int main() {
    // Set interrupt
    #if PLATFORM_WINDOWS
    signal(SIGTERM, handle_signal);
    signal(SIGINT, handle_signal);
    #else
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.__sigaction_u.__sa_handler = handle_signal;
    sigaction(SIGTERM, &sa, NULL);
    sigaction(SIGINT, &sa, NULL);
    #endif

    if (!NET_Init()) {
        fprintf(stderr, "Could not initialize sockets\n");
        return 1;
    }

    puts("Echo server running...");

    while (running) {
        char buffer[256];
        size_t message_len;
        NET_Addr address;
        while (NET_ReceiveDataFrom(buffer, sizeof(buffer) - 1, &message_len, &address)) {
            // Print message
            char *addr_s = NET_AddrToString(address);
            buffer[message_len] = '\0';
            printf("Received message from %s: '%s'\n", addr_s, buffer);

            // Echo
            if (NET_SendDataTo(buffer, message_len, address)) {
                printf("Sent echo to %s\n", addr_s);
            } else {
                perror("Could not send echo");
            }
        }

        if (errno == EAGAIN) {
            #if PLATFORM_WINDOWS
            Sleep(10);
            #else
            usleep(10000);
            #endif
        } else {
            perror(NULL);
        }
    }

    NET_Close();

    puts("Echo server closed.");
}