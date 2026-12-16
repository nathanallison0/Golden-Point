#include <network.h>
#include <stdlib.h>
#include <platform.h>
#include <string.h>
#include <stdio.h>

#if PLATFORM_WINDOWS
#include <winsock2.h>
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <unistd.h>
#include <arpa/inet.h>
#endif

#define PORT 30002

static struct sockaddr_in base_address;
static int socket_handle;

void sockaddr_of(NET_Addr addr, struct sockaddr_in *dest) {
    memcpy(dest, &base_address, sizeof(base_address));
    dest->sin_addr.s_addr = addr;
}

bool NET_Init(void) {
    // Initialize sockets
    #if PLATFORM_WINDOWS
    WSADATA wsadata;
    if (WSAStartup(MAKEWORD(2, 2), &wsadata) != 0) {
        return false;
    }
    #endif

    // Get socket handle
    socket_handle = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (socket_handle < 0) {
        perror("failed to create network socket");
        return false;
    }

    // Set base address and port for communication
    memset(&base_address, 0, sizeof(base_address));
    base_address.sin_family = AF_INET;
    base_address.sin_port = htons((unsigned short) PORT);

    // Bind socket for receiving data
    struct sockaddr_in address;
    sockaddr_of(INADDR_ANY, &address);
    if (bind(socket_handle, (const struct sockaddr *) &address, sizeof(struct sockaddr_in)) != 0) {
        perror("failed to bind network socket");
        return false;
    }

    // Set non-blocking
    #if PLATFORM_WINDOWS
    DWORD non_blocking = 1;
    if (ioctlsocket(socket_handle, FIONBIO, &non_blocking) != 0) {
        perror("failed to set network socket to non-blocking mode");
        return false;
    }
    #else
    if (fcntl(socket_handle, F_SETFL, O_NONBLOCK) == -1) {
        perror("failed to set network socket to non-blocking mode");
        return false;
    }
    #endif
    
    return true;
}

void NET_Close(void) {
    #if PLATFORM_WINDOWS
    closesocket(socket_handle);
    WSACleanup();
    #else
    close(socket_handle);
    #endif
}

bool NET_StringToAddr(char *s, NET_Addr *dest) {
    NET_Addr addr = inet_addr(s);
    if (addr == INADDR_NONE) {
        return false;
    }
    *dest = addr;
    return true;
}

char *NET_AddrToString(NET_Addr addr) {
    return inet_ntoa(*((struct in_addr *) &addr));
}

bool NET_SendDataTo(void *data, size_t size, NET_Addr addr) {
    // Set destination sock address
    struct sockaddr_in addr_sock;
    sockaddr_of(addr, &addr_sock);

    int sent_bytes = sendto(
        socket_handle,
        data,
        size,
        0,
        (struct sockaddr *) &addr_sock,
        sizeof(addr_sock)
    );

    return sent_bytes == size;
}

bool NET_ReceiveDataFrom(void *buffer, size_t buffer_size, size_t *data_len, NET_Addr *addr) {
    #if PLATFORM_WINDOWS
    typedef int socklen_t;
    #endif

    struct sockaddr_in from;
    socklen_t from_length = sizeof(from);

    ssize_t bytes = recvfrom(
        socket_handle,
        buffer,
        buffer_size,
        0,
        (struct sockaddr *) &from,
        &from_length
    );

    if (bytes == -1) {
        // Assign errno to EGAIN if on windows
        #if PLATFORM_WINDOWS
        if (WSAGetLastError() == WSAEWOULDBLOCK) {
            errno = EAGAIN;
        }
        #endif

        return false;
    }

    *data_len = (size_t) bytes;
    *addr = from.sin_addr.s_addr;
    return true;
}