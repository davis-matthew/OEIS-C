/*
 * A143718  Complement of A135130.
 * https://oeis.org/A143718
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th positive integer not in A135130 (A135130: for all
 *            primes q, 3<=q<=M=max(e_p)+1, e_q >= Sum_r floor(log_q(e_r+1)));
 *            computed by search with trial-division factoring
 * Range:     u8 n <= 60, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

static bool A143718_small_prime(unsigned q)
{
    if (q < 2) return false;
    for (unsigned d = 2; d * d <= q; ++d)
        if (q % d == 0) return false;
    return true;
}

/* true if k is in A135130 */
static bool A143718_in_A135130(uint64_t k)
{
    uint64_t ps[64];
    unsigned es[64];
    size_t cnt = 0;
    uint64_t t = k;

    for (uint64_t p = 2; p * p <= t; p += (p == 2 ? 1 : 2)) {
        if (t % p == 0) {
            unsigned e = 0;
            while (t % p == 0) { t /= p; ++e; }
            ps[cnt] = p;
            es[cnt++] = e;
        }
    }
    if (t > 1) { ps[cnt] = t; es[cnt++] = 1; }

    unsigned M = 1;
    for (size_t i = 0; i < cnt; ++i)
        if (es[i] + 1 > M) M = es[i] + 1;

    for (unsigned q = 3; q <= M; ++q) {
        if (!A143718_small_prime(q)) continue;
        unsigned needed = 0;
        for (size_t j = 0; j < cnt; ++j) {
            unsigned v = es[j] + 1;
            while (v >= q) { v /= q; ++needed; }
        }
        unsigned eq = 0;
        for (size_t j = 0; j < cnt; ++j)
            if (ps[j] == q) { eq = es[j]; break; }
        if (eq < needed) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    static uint64_t *terms = NULL;
    static size_t count = 0;
    static size_t cap = 0;
    static uint64_t cur = 1;

    while (count < (size_t)n) {
        if (!A143718_in_A135130(cur)) {
            if (count == cap) {
                size_t ncap = cap ? cap * 2 : 256;
                uint64_t *nt = (uint64_t *)realloc(terms, ncap * sizeof(uint64_t));
                if (!nt) abort();
                terms = nt;
                cap = ncap;
            }
            terms[count++] = cur;
        }
        ++cur;
    }
    return (seq_t)terms[n - 1];
}
