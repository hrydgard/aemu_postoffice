#ifndef __SOCK_IMPL_COMMON_H
#define __SOCK_IMPL_COMMON_H

#include <stdbool.h>

#if defined(__unix) || defined(__APPLE__) || defined(__PSP__)
#include <netinet/in.h>
#endif

#ifdef _WIN32
#include <winsock2.h>
#include <ws2ipdef.h>
#include <windows.h>
#endif

#include "postoffice_client.h"

typedef struct sockaddr_in native_sock_addr;

#ifdef __PSP__
typedef int native_sock6_addr;
#else
typedef struct sockaddr_in6 native_sock6_addr;
#endif

#define NATIVE_SOCK_ABORTED -100

void to_native_sock_addr(native_sock_addr *dst, const struct aemu_post_office_sock_addr *src);
void to_native_sock6_addr(native_sock6_addr *dst, const struct aemu_post_office_sock6_addr *src);

int native_connect_tcp_sock(void *addr, int addrlen);
int native_close_tcp_sock(int sock);
int native_send_till_done(int fd, const char *buf, int len, bool non_block, bool *abort);
int native_recv_till_done(int fd, char *buf, int len, bool non_block, bool *abort);
int native_recv(int fd, char *buf, int len);
int native_peek(int fd, char *buf, int len);
bool native_send_buf_not_full(int fd);
bool native_hung_up(int fd);
// Detect a peer that vanished without closing (idle 2s, then 3 probes 1s apart).
void native_enable_keepalive(int fd);
// Move new_fd onto old_fd's number and close new_fd. Returns false if unsupported.
bool native_replace_tcp_sock(int old_fd, int new_fd);
// Cumulative bytes the peer has acknowledged and bytes still unacknowledged
// (or unsent) on a connected TCP socket. False where the OS cannot say.
bool native_tcp_tx_progress(int fd, uint64_t *acked, uint32_t *inflight);

#endif
