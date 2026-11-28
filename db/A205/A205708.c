/*
 * A205708  Prime(A205706(n)), the n-th number s(j) such that 8 divides
 *          s(k)-s(j), where the pairs (k,j) are given by A205705 and A205706.
 * https://oeis.org/A205708
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = prime(A205706(n)); computed by a prime search: for each
 *            prime p(k), in order, list every earlier prime p(j) with p(j) ==
 *            p(k) (mod 8), j ascending
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

static uint32_t *A205708_cache = NULL;
static size_t A205708_len = 0, A205708_cap = 0;
static uint32_t *A205708_pr = NULL;
static size_t A205708_pn = 0, A205708_pcap = 0;
static uint32_t A205708_next = 2;

static void A205708_push(uint32_t v)
{
    if (A205708_len == A205708_cap) {
        A205708_cap = A205708_cap ? A205708_cap * 2 : 1024;
        A205708_cache = (uint32_t *)realloc(A205708_cache, A205708_cap * sizeof(uint32_t));
        if (!A205708_cache) abort();
    }
    A205708_cache[A205708_len++] = v;
}

static void A205708_step(void)
{
    uint32_t x = A205708_next;
    for (;; ++x) {
        int ok = (x >= 2);
        for (size_t i = 0; ok && i < A205708_pn; ++i) {
            uint32_t p = A205708_pr[i];
            if ((uint64_t)p * p > x) break;
            if (x % p == 0) ok = 0;
        }
        if (ok) break;
    }
    if (A205708_pn == A205708_pcap) {
        A205708_pcap = A205708_pcap ? A205708_pcap * 2 : 1024;
        A205708_pr = (uint32_t *)realloc(A205708_pr, A205708_pcap * sizeof(uint32_t));
        if (!A205708_pr) abort();
    }
    A205708_pr[A205708_pn++] = x;
    A205708_next = x + 1;
    for (size_t j = 0; j + 1 < A205708_pn; ++j)
        if (((A205708_pr[j] - x) & 7U) == 0)
            A205708_push(A205708_pr[j]);
}

seq_t a(idx_t n)
{
    while (A205708_len < (size_t)n) A205708_step();
    return (seq_t)A205708_cache[(size_t)n - 1];
}
