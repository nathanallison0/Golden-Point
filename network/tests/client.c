#include <network.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#if PLATFORM_WINDOWS
#include <winsock2.h>
#else
#include <unistd.h>
#endif

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: client [message] [address]\n");
        return 1;
    }

    if (!NET_Init()) {
        fprintf(stderr, "Could not initialize network\n");
        return 1;
    }

    NET_Addr addr;
    if (!NET_StringToAddr(argv[2], &addr)) {
        fprintf(stderr, "Not a valid address: '%s'\n", argv[2]);
        return 1;
    }

    if (!NET_SendDataTo(argv[1], strlen(argv[1]), addr)) {
        perror("Could not send message");
        return 1;
    }

    bool got_response = false;
    for (int try = 0; try < 200; try++) {
        char buffer[256];
        size_t response_len;
        if (NET_ReceiveDataFrom(buffer, sizeof(buffer) - 1, &response_len, &addr)) {
            got_response = true;
            buffer[response_len] = '\0';
            printf("Got response from %s: '%s'\n", NET_AddrToString(addr), buffer);
            break;
        } else if (errno == EAGAIN) {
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

    if (!got_response) {
        puts("No response.");
        return 1;
    }

    return 0;
}