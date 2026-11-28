/*
 * A163098  a(n) = A127219(n)/2.
 * https://oeis.org/A163098
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A127219(n)/2, where A127219(n) is the n-th even m with
 *            p(m) even; computed by a search using Euler's pentagonal
 *            recurrence for the parity of p(m)
 * Range:     u8 n <= 65, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint8_t *A163098_par = NULL;
static uint64_t A163098_plen = 0, A163098_pcap = 0;
static uint64_t *A163098_res = NULL;
static uint64_t A163098_rcnt = 0, A163098_rcap = 0;
static uint64_t A163098_next = 2;

seq_t a(idx_t n)
{
    if (A163098_par == NULL) {
        A163098_pcap = 1024;
        A163098_par = (uint8_t *)malloc(A163098_pcap);
        A163098_par[0] = 1;
        A163098_plen = 1;
        A163098_rcap = 256;
        A163098_res = (uint64_t *)malloc(A163098_rcap * sizeof(uint64_t));
    }
    while (A163098_rcnt < (uint64_t)n) {
        uint64_t m = A163098_next;
        if (m >= A163098_pcap) {
            uint64_t nc = A163098_pcap * 2;
            while (nc <= m) nc *= 2;
            uint8_t *t = (uint8_t *)realloc(A163098_par, nc);
            if (!t) abort();
            A163098_par = t;
            A163098_pcap = nc;
        }
        for (uint64_t i = A163098_plen; i <= m; ++i) {
            uint8_t v = 0;
            for (uint64_t k = 1;; ++k) {
                uint64_t p1 = k * (3 * k - 1) / 2;
                if (p1 > i) break;
                v ^= A163098_par[i - p1];
                uint64_t p2 = k * (3 * k + 1) / 2;
                if (p2 <= i) v ^= A163098_par[i - p2];
            }
            A163098_par[i] = v;
        }
        if (A163098_plen <= m) A163098_plen = m + 1;
        if (A163098_par[m] == 0) {
            if (A163098_rcnt == A163098_rcap) {
                uint64_t nc = A163098_rcap * 2;
                uint64_t *t = (uint64_t *)realloc(A163098_res, nc * sizeof(uint64_t));
                if (!t) abort();
                A163098_res = t;
                A163098_rcap = nc;
            }
            A163098_res[A163098_rcnt++] = m / 2;
        }
        A163098_next += 2;
    }
    return (seq_t)A163098_res[n - 1];
}
