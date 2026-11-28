/*
 * A205725  (prime(k)-prime(j))/10, where the pairs (k,j) are given by A205720
 *          and A205721.
 * https://oeis.org/A205725
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (prime(k)-prime(j))/10 for the n-th pair (k,j), j<k,
 *            prime(k) == prime(j) (mod 10), pairs ordered by k then j
 *            (A205720, A205721); computed by incremental prime generation
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *A205725_pr = NULL;
static size_t A205725_np = 0, A205725_pcap = 0;
static uint64_t *A205725_sq = NULL;
static size_t A205725_ns = 0, A205725_scap = 0;

static void A205725_push(uint64_t v)
{
    if (A205725_ns == A205725_scap) {
        A205725_scap = A205725_scap ? A205725_scap * 2 : 256;
        A205725_sq = (uint64_t *)realloc(A205725_sq, A205725_scap * sizeof(uint64_t));
    }
    A205725_sq[A205725_ns++] = v;
}

static void A205725_next(void)
{
    uint64_t c = A205725_np ? A205725_pr[A205725_np - 1] + 1 : 2;
    for (;; ++c) {
        bool ok = true;
        for (size_t i = 0; i < A205725_np; ++i) {
            uint64_t p = A205725_pr[i];
            if (p * p > c) break;
            if (c % p == 0) { ok = false; break; }
        }
        if (ok && c >= 2) break;
    }
    if (A205725_np == A205725_pcap) {
        A205725_pcap = A205725_pcap ? A205725_pcap * 2 : 64;
        A205725_pr = (uint64_t *)realloc(A205725_pr, A205725_pcap * sizeof(uint64_t));
    }
    A205725_pr[A205725_np++] = c;
    for (size_t j = 0; j + 1 < A205725_np; ++j)
        if (A205725_pr[j] % 10 == c % 10)
            A205725_push((c - A205725_pr[j]) / 10);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A205725_ns < (size_t)n)
        A205725_next();
    return (seq_t)A205725_sq[n - 1];
}
