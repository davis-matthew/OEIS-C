/*
 * A162341  a(n) = number of grid points P(x,y) that are covered by a polyedge
 *          as the graph of the "mountain path" function for prime numbers,
 *          where x=n and y=0..oo.
 * https://oeis.org/A162341
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (prime(n+1) - prime(n-1))/2 + (-1)^n for n>=3; a(0)=1,
 *            a(1)=1, a(2)=3
 * Range:     u8 n <= 102, u16 n <= 102, u32 n <= 102, u64 n <= 102,
 *            u128 n <= 102, big any n
 * Validated: partial, pass, 103 terms through n = 102 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static uint64_t *A162341_pr = NULL;
static size_t A162341_len = 0, A162341_cap = 0;

static void A162341_ensure(size_t need)
{
    if (A162341_len >= need) return;
    if (A162341_cap < need + 16) {
        A162341_cap = need + 16;
        A162341_pr = (uint64_t *)realloc(A162341_pr, A162341_cap * sizeof(uint64_t));
    }
    uint64_t c = (A162341_len == 0) ? 2 : A162341_pr[A162341_len - 1] + 1;
    while (A162341_len < need) {
        int ok = 1;
        for (size_t i = 0; i < A162341_len; ++i) {
            uint64_t p = A162341_pr[i];
            if (p * p > c) break;
            if (c % p == 0) { ok = 0; break; }
        }
        if (ok) A162341_pr[A162341_len++] = c;
        ++c;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    if (n == 1) return (seq_t)1;
    if (n == 2) return (seq_t)3;
    A162341_ensure((size_t)n + 1);
    uint64_t d = (A162341_pr[n] - A162341_pr[n - 2]) / 2;
    seq_t r = (seq_t)d;
    if (n & 1) r = r - 1; else r = r + 1;
    return r;
}
