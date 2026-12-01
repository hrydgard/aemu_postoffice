#ifndef __MUTEX_IMPL_H
#define __MUTEX_IMPL_H

#ifdef __cplusplus
extern "C" {
#endif

void init_sock_alloc_mutex();
void lock_sock_alloc_mutex();
void unlock_sock_alloc_mutex();

void init_drain_mutex();
void lock_drain_mutex();
void unlock_drain_mutex();
// Nonzero when the lock was taken.
int try_lock_drain_mutex();

// Network test simulator queues (pdp_send hold-back).
void init_netsim_mutex();
void lock_netsim_mutex();
void unlock_netsim_mutex();

#ifdef __cplusplus
}
#endif

#endif
