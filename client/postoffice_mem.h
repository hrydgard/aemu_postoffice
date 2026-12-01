#ifndef __POSTOFFICE_MEM_H
#define __POSTOFFICE_MEM_H

#include <stdint.h>
#include "sock_impl.h"

#include "postoffice_client.h"
#include "../aemu_postoffice_packets.h"

// Received relay data waiting for the game. A crowded Battle Lobby sends far
// more than one datagram's worth while the game is busy; the relay closes a
// session once ~500 KB waits for it, so the client keeps reading into here and
// drops the oldest queued datagrams (as a full UDP buffer would) instead.
#define AEMU_POSTOFFICE_PDP_RECV_BUF (128 * 1024)

struct pdp_session{
	char *pdp_mac[6];
	int16_t pdp_port;
	int sock;
	bool dead;
	bool abort;
	char recv_ring_buf[AEMU_POSTOFFICE_PDP_RECV_BUF];
	int recv_ring_buf_start;
	int recv_ring_buf_used;
	int buffered_data;
	int bytes_till_next_header;
	int last_block_size;
	bool recving;
	bool sending;
	// Kept for reconnecting with the original init packet.
	char server_addr[sizeof(native_sock6_addr) > sizeof(native_sock_addr) ? sizeof(native_sock6_addr) : sizeof(native_sock_addr)];
	int server_addrlen;
	int revives_since_data;
	int sends_since_revive;
	// The first native socket number. Stays fixed across revives, so callers
	// can identify the session even where a socket cannot be renumbered.
	int identity;
	// Bytes read from the relay stream; lets a caller see a silent link.
	unsigned int bytes_received;
	// Background pump (aemu_post_office_pdp_pump). All below change only under
	// the drain mutex. A session is pumped only while `pumpable`.
	bool pumpable;
	// The pump hit a stream error; the next foreground receive handles it
	// (revive or end), so the pump never reconnects or closes a session.
	bool pending_failure;
	// Most bytes kept queued (0 = the whole ring buffer).
	int recv_limit;
	int peak_used;
	unsigned int dropped_datagrams;
	unsigned int dropped_bytes;
	unsigned int pumped_bytes;
	unsigned int failures;
	// Network test simulator (aemu_post_office_set_send_netsim): datagrams
	// held back until their due time, oldest first. Owned by the sending thread.
	void *netsim_head;
	void *netsim_tail;
	double netsim_last_due;
};

struct ptp_listen_session{
	char *ptp_mac[6];
	int16_t ptp_port;
	int sock;
	bool dead;
	bool abort;
	char addr[sizeof(native_sock6_addr) > sizeof(native_sock_addr) ? sizeof(native_sock6_addr) : sizeof(native_sock_addr)];
	int addrlen;
	bool accepting;
};

struct ptp_session{
	int sock;
	bool dead;
	bool abort;
	char recv_ring_buf[AEMU_POSTOFFICE_PTP_BLOCK_MAX];
	int recv_ring_buf_start;
	int recv_ring_buf_used;
	int bytes_till_next_header;
	bool recving;
	bool sending;
};

#ifdef __cplusplus
extern "C" {
#endif

extern int NUM_PDP_SESSIONS;
extern int NUM_PTP_LISTEN_SESSIONS;
extern int NUM_PTP_SESSIONS;

extern struct pdp_session *pdp_sessions;
extern struct ptp_listen_session *ptp_listen_sessions;
extern struct ptp_session *ptp_sessions;

void init_postoffice_mem();

#ifdef __cplusplus
}
#endif

#endif
