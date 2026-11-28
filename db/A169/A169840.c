/*
 * A169840  a(n) = position of n in A169839.
 * https://oeis.org/A169840
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k where A169839(k) = n (inverse of the EKG sequence
 *            started at 4, 2); computed by generating A169839 lazily with
 *            per-prime pointers to the smallest unused multiple
 * Range:     u8 n <= 74, u16 n <= 74, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 74 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

static uint64_t *e4_pos = NULL;   /* e4_pos[v] = 1-based position of v, 0 if unused */
static uint64_t *e4_ptr = NULL;   /* e4_ptr[p] = candidate multiple of prime p */
static size_t e4_cap = 0;
static uint64_t e4_last = 0;
static uint64_t e4_len = 0;

static void e4_ensure(size_t m)
{
    if (m < e4_cap) return;
    size_t nc = e4_cap ? e4_cap : 1024;
    while (nc <= m) nc <<= 1;
    uint64_t *np = (uint64_t *)realloc(e4_pos, nc * sizeof(uint64_t));
    if (!np) exit(1);
    e4_pos = np;
    uint64_t *nq = (uint64_t *)realloc(e4_ptr, nc * sizeof(uint64_t));
    if (!nq) exit(1);
    e4_ptr = nq;
    memset(e4_pos + e4_cap, 0, (nc - e4_cap) * sizeof(uint64_t));
    memset(e4_ptr + e4_cap, 0, (nc - e4_cap) * sizeof(uint64_t));
    e4_cap = nc;
}

static uint64_t e4_try_prime(uint64_t p, uint64_t best)
{
    e4_ensure((size_t)p + 1);
    uint64_t c = e4_ptr[p] ? e4_ptr[p] : p;
    for (;;) {
        e4_ensure((size_t)c + 1);
        if (!e4_pos[c]) break;
        c += p;
    }
    e4_ptr[p] = c;
    return (c < best) ? c : best;
}

static void e4_step(void)
{
    uint64_t x = e4_last;
    uint64_t best = UINT64_MAX;
    for (uint64_t p = 2; p * p <= x; p++) {
        if (x % p) continue;
        while (x % p == 0) x /= p;
        best = e4_try_prime(p, best);
    }
    if (x > 1) best = e4_try_prime(x, best);
    e4_ensure((size_t)best + 1);
    e4_len++;
    e4_pos[best] = e4_len;
    e4_last = best;
}

seq_t a(idx_t n)
{
    if (e4_len == 0) {
        e4_ensure(16);
        e4_pos[4] = 1;
        e4_pos[2] = 2;
        e4_len = 2;
        e4_last = 2;
    }
    if (n < 2) return (seq_t)0;
    for (;;) {
        if ((size_t)n < e4_cap && e4_pos[n]) return (seq_t)e4_pos[n];
        e4_step();
    }
}
