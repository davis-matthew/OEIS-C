/*
 * A196439  a(n) = the sum of numbers k <= n such that GCQ_A(n, k) = LCQ_A(n,
 *          k) = 0 (see definition in comments).
 * https://oeis.org/A196439
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sum of k <= n such that the greatest (LCM) and least
 *            common (DIVISORS) non‑divisors of n and k are zero. This is
 *            equivalent to: for every integer q (1 <= q <= min(n,k)), q
 *            divides n or q divides k. The implementation precomputes for
 *            each k the least common multiple (LCM) of all integers <=...
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-22)
 * Helpers:   gcd_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/gcd_u64.h"

/* Compute LCM(lcm, q) capped at CAP (here 10001) */
static uint64_t _lcm_cap(uint64_t l, uint64_t q, uint64_t CAP)
{
    uint64_t g = gcd_u64(l, q);
    uint64_t div = l / g;
    if (div > CAP / q) return CAP + 1; /* overflow or exceed cap */
    uint64_t res = div * q;
    if (res > CAP) return CAP + 1;
    return res;
}

static size_t _max_k = 0;
static uint64_t *_L = NULL;

/* Euclidean GCD for uint64_t */

/* Ensure that array _L is computed up to at least n (max of current). */
static void _ensure_up_to(idx_t n)
{
    if (n <= _max_k) return;
    size_t new_max = (size_t)n;
    uint64_t *new_L = (uint64_t*)malloc((new_max + 1) * sizeof(uint64_t));
    if (!new_L) return; /* silently handle memory failure */
    if (_L) {
        memcpy(new_L, _L, (_max_k + 1) * sizeof(uint64_t));
        free(_L);
    }
    /* the lcm only has to be compared with n, so it saturates near 2^63
       (the old cap of 10001 marked every k with a larger lcm unusable, wrong
       for n > 10001: a(10002) = 10) */
    const uint64_t CAP = (uint64_t)1 << 62;
    for (size_t k = _max_k + 1; k <= new_max; ++k) {
        uint64_t l = 1;
        for (size_t q = 1; q <= k; ++q) {
            if (k % q == 0) continue;      /* q divides k -> skip */
            l = _lcm_cap(l, q, CAP);
            if (l > CAP) break;            /* no need to continue */
        }
        if (l > CAP) l = CAP + 1;          /* mark as unusable */
        new_L[k] = l;
    }
    _L = new_L;
    _max_k = new_max;
}

seq_t a(idx_t n)
{
    /* n is at least 1 */
    _ensure_up_to(n);

    seq_t sum = 0;
    for (size_t k = 1; k <= n; ++k) {
        uint64_t lk = _L[k];
        if (lk == 0) continue;            /* should not happen */
        if (lk <= (uint64_t)n && ((uint64_t)n % lk) == 0) {
            sum += (seq_t)k;
        }
    }
    return sum;
}
