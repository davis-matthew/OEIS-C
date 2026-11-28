/*
 * A256219  Indices of prime terms in A121216.
 * https://oeis.org/A256219
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index m such that A121216(m) is the n-th prime term;
 *            computed by generating A121216 (a(1)=1, a(2)=2, then smallest
 *            unused positive integer coprime to a(m-2)) and recording indices
 *            with prime values
 * Range:     u8 n <= 54, u16 n <= 6542, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

static seq_t *A256219_seq = NULL;
static size_t A256219_len = 0, A256219_cap = 0;
static bool *A256219_used = NULL;
static size_t A256219_ucap = 0;
static size_t A256219_lo = 1;
static idx_t *A256219_pidx = NULL;
static size_t A256219_pcnt = 0, A256219_pcap = 0;

static void A256219_ensure(size_t k)
{
    if (k <= A256219_ucap) return;
    size_t nc = A256219_ucap ? A256219_ucap * 2 : 64;
    while (nc < k) nc <<= 1;
    bool *t = (bool *)realloc(A256219_used, (nc + 1) * sizeof(bool));
    for (size_t i = A256219_ucap + 1; i <= nc; ++i) t[i] = false;
    if (A256219_ucap == 0) t[0] = false;
    A256219_used = t;
    A256219_ucap = nc;
}

static bool A256219_isprime(unsigned long long v)
{
    if (v < 2) return false;
    if (v < 4) return true;
    if (v % 2 == 0) return false;
    for (unsigned long long d = 3; d * d <= v; d += 2)
        if (v % d == 0) return false;
    return true;
}

static void A256219_push_prime(idx_t m)
{
    if (A256219_pcnt == A256219_pcap) {
        A256219_pcap = A256219_pcap ? A256219_pcap * 2 : 64;
        A256219_pidx = (idx_t *)realloc(A256219_pidx, A256219_pcap * sizeof(idx_t));
    }
    A256219_pidx[A256219_pcnt++] = m;
}

static void A256219_append(seq_t v)
{
    if (A256219_len == A256219_cap) {
        size_t nc = A256219_cap ? A256219_cap * 2 : 64;
        if (A256219_seq == NULL) A256219_seq = mem_new(seq_t, nc);
        else A256219_seq = mem_resize(seq_t, A256219_seq, nc);
        A256219_cap = nc;
    }
    A256219_seq[A256219_len++] = v;
    if (A256219_isprime((unsigned long long)v))
        A256219_push_prime((idx_t)A256219_len);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (A256219_len == 0) {
        A256219_ensure(64);
        A256219_used[1] = true;
        A256219_used[2] = true;
        A256219_lo = 3;
        A256219_append((seq_t)1);
        A256219_append((seq_t)2);
    }
    while (A256219_pcnt < (size_t)n) {
        seq_t pp = A256219_seq[A256219_len - 2];
        while (A256219_used[A256219_lo] ) {
            ++A256219_lo;
            A256219_ensure(A256219_lo);
        }
        size_t cand = A256219_lo;
        for (;;) {
            A256219_ensure(cand);
            if (!A256219_used[cand] && gcd((seq_t)cand, pp) == (seq_t)1) break;
            ++cand;
        }
        A256219_used[cand] = true;
        A256219_append((seq_t)cand);
    }
    return (seq_t)A256219_pidx[(size_t)(n - 1)];
}
