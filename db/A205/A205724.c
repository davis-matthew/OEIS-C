/*
 * A205724  prime(k)-prime(j), where the pairs (k,j) are given by A205720 and
 *          A205721.
 * https://oeis.org/A205724
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = prime(k)-prime(j), where (k,j) is the n-th pair with j<k
 *            and prime(k) == prime(j) (mod 10), pairs listed by increasing k
 *            then increasing j (A205720, A205721); computed by incremental
 *            prime generation
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *A205724_pr = NULL;
static size_t A205724_np = 0, A205724_pcap = 0;
static uint64_t *A205724_sq = NULL;
static size_t A205724_ns = 0, A205724_scap = 0;

static void A205724_push(uint64_t v)
{
    if (A205724_ns == A205724_scap) {
        A205724_scap = A205724_scap ? A205724_scap * 2 : 256;
        A205724_sq = (uint64_t *)realloc(A205724_sq, A205724_scap * sizeof(uint64_t));
    }
    A205724_sq[A205724_ns++] = v;
}

static void A205724_next(void)
{
    uint64_t c = A205724_np ? A205724_pr[A205724_np - 1] + 1 : 2;
    for (;; ++c) {
        bool ok = true;
        for (size_t i = 0; i < A205724_np; ++i) {
            uint64_t p = A205724_pr[i];
            if (p * p > c) break;
            if (c % p == 0) { ok = false; break; }
        }
        if (ok && c >= 2) break;
    }
    if (A205724_np == A205724_pcap) {
        A205724_pcap = A205724_pcap ? A205724_pcap * 2 : 64;
        A205724_pr = (uint64_t *)realloc(A205724_pr, A205724_pcap * sizeof(uint64_t));
    }
    A205724_pr[A205724_np++] = c;
    for (size_t j = 0; j + 1 < A205724_np; ++j)
        if (A205724_pr[j] % 10 == c % 10)
            A205724_push(c - A205724_pr[j]);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A205724_ns < (size_t)n)
        A205724_next();
    return (seq_t)A205724_sq[n - 1];
}
