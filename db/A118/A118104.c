/*
 * A118104  Primes in A118103.
 * https://oeis.org/A118104
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime among the terms of A118103, where A118103(0) =
 *            1 and A118103(k) = A118103(k-1) + d_k. The differences d_k are 0
 *            repeated A118103(0) times, then 1 repeated A118103(1) times,
 *            then 2 repeated A118103(2) times, and so on. Computed by
 *            generating A118103 and testing each term for prim...
 * Range:     u8 n <= 5, u16 n <= 252, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   is_prime_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"
#include "../utils/is_prime_seq.h"

static seq_t *A118104_G = NULL;
static idx_t A118104_G_len = 0, A118104_G_cap = 0;
static seq_t *A118104_P = NULL;
static idx_t A118104_P_len = 0, A118104_P_cap = 0;
static idx_t A118104_diff = 0;
static seq_t A118104_rem = 0;
static bool A118104_dead = false;

static void A118104_push_g(seq_t v)
{
    if (A118104_G_len == A118104_G_cap) {
        idx_t nc = A118104_G_cap ? A118104_G_cap * 2 : 64;
        A118104_G = mem_resize(seq_t, A118104_G, nc);
        A118104_G_cap = nc;
    }
    A118104_G[A118104_G_len++] = v;
}

static void A118104_push_p(seq_t v)
{
    if (A118104_P_len == A118104_P_cap) {
        idx_t nc = A118104_P_cap ? A118104_P_cap * 2 : 64;
        A118104_P = mem_resize(seq_t, A118104_P, nc);
        A118104_P_cap = nc;
    }
    A118104_P[A118104_P_len++] = v;
}

seq_t a(idx_t n)
{
    if (A118104_G_len == 0) {
        A118104_push_g((seq_t)1);
        A118104_diff = 0;
        A118104_rem = (seq_t)1;
    }
    while (A118104_P_len < n && !A118104_dead) {
        seq_t prev = A118104_G[A118104_G_len - 1];
        seq_t t = prev + (seq_t)A118104_diff;
        if (t < prev) { A118104_dead = true; break; }
        A118104_push_g(t);
        A118104_rem--;
        if (A118104_rem == 0) {
            A118104_diff++;
            A118104_rem = A118104_G[A118104_diff];
        }
        if (is_prime_seq(t))
            A118104_push_p(t);
    }
    if (n >= 1 && n <= A118104_P_len)
        return A118104_P[n - 1];
    return (seq_t)0;
}
