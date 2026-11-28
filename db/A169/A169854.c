/*
 * A169854  a(n) = position of n in A169853.
 * https://oeis.org/A169854
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k where A169853(k) = n; A169853 is the EKG-type sequence
 *            starting with 11 (each term is the smallest unused number
 *            sharing a factor with the previous term). Computed by lazy
 *            generation with per-prime pointers to the smallest unused
 *            multiple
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

static uint32_t *A169854_pos = NULL;
static uint32_t *A169854_ptr = NULL;
static size_t A169854_cap = 0;
static uint32_t A169854_last = 0;
static uint32_t A169854_len = 0;

static void A169854_ensure(size_t m)
{
    if (m < A169854_cap) return;
    size_t nc = A169854_cap ? A169854_cap : 1024;
    while (nc <= m) nc <<= 1;
    uint32_t *np = (uint32_t *)realloc(A169854_pos, nc * sizeof(uint32_t));
    if (!np) exit(1);
    A169854_pos = np;
    uint32_t *nq = (uint32_t *)realloc(A169854_ptr, nc * sizeof(uint32_t));
    if (!nq) exit(1);
    A169854_ptr = nq;
    memset(A169854_pos + A169854_cap, 0, (nc - A169854_cap) * sizeof(uint32_t));
    memset(A169854_ptr + A169854_cap, 0, (nc - A169854_cap) * sizeof(uint32_t));
    A169854_cap = nc;
}

static void A169854_step(void)
{
    uint32_t x = A169854_last;
    uint32_t best = UINT32_MAX;
    for (uint32_t p = 2; (uint64_t)p * p <= x || x > 1; p++) {
        if (x % p) {
            if ((uint64_t)p * p > x) p = x - 1;
            continue;
        }
        while (x % p == 0) x /= p;
        A169854_ensure(p + 1);
        uint32_t c = A169854_ptr[p] ? A169854_ptr[p] : p;
        for (;;) {
            A169854_ensure((size_t)c + 1);
            if (!A169854_pos[c]) break;
            c += p;
        }
        A169854_ptr[p] = c;
        if (c < best) best = c;
    }
    A169854_ensure((size_t)best + 1);
    A169854_len++;
    A169854_pos[best] = A169854_len;
    A169854_last = best;
}

seq_t a(idx_t n)
{
    if (A169854_len == 0) {
        A169854_ensure(64);
        A169854_pos[11] = 1;
        A169854_len = 1;
        A169854_last = 11;
    }
    for (;;) {
        if ((uint64_t)n < A169854_cap && A169854_pos[n]) return (seq_t)A169854_pos[n];
        A169854_step();
    }
}
