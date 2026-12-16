#ifndef _GPOINT_NETWORK_H_
#define _GPOINT_NETWORK_H_

#include <stdbool.h>
#include <platform.h>
#include <stdlib.h>

#if PLATFORM_WINDOWS
typedef unsigned long NET_Addr;
#else
typedef unsigned int NET_Addr;
#endif

/**
 * Readies the use of network sockets in the program. Must be called
 * before any network calls.
 * 
 * \return `true` if sockets are ready, `false` if an error occurred
 */
bool NET_Init(void);

/**
 * Closes down socket use in the program. No network calls should be
 * made after calling this function.
 */
void NET_Close(void);

/**
 * Converts an IPV4 address to its numerical value for use in network
 * calls.
 * 
 * \param s An IPV4 address string a.b.c.d
 * \param dest A pointer to memory where the numerical address will
 * be stored
 * \return `true` if `s` is a valid IPV4 address. `false` if not, and
 * no value will be written to `dest`
 */
bool NET_StringToAddr(char *s, NET_Addr *dest);

/**
 * Converts the numerical value of an address to a string.
 * 
 * \param addr The address to convert
 * \return The string representation of the address
 */
char *NET_AddrToString(NET_Addr addr);

/**
 * Sends data over the network to the specified address.
 * 
 * \param data The data to send
 * \param size The size of data to send
 * \param addr The address to send to
 * \return `true` if data was sent successfully, otherwise `false`
 */
bool NET_SendDataTo(void *data, size_t size, NET_Addr addr);

/**
 * Captures data sent over the network.
 * 
 * \param buffer Buffer to hold the data
 * \param buffer_size The size of the buffer
 * \param data_len Set to the length of data received on success
 * \param addr Set to the source address of the data on success
 * \return `true` if data could be received, otherwise `false`.
 * If no data could be received and errno == EAGAIN, there was
 * no data to be captured.
 */
bool NET_ReceiveDataFrom(void *buffer, size_t buffer_size, size_t *data_len, NET_Addr *addr);

#endif