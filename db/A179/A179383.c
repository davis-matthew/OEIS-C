/*
 * A179383  a(n) = 2*k(n)-1 where k(n) is the sequence of positions of records
 *          in A179382.
 * https://oeis.org/A179383
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*k(n)-1 where k(n) are the positions of records in
 *            A179382 (A179382(k) = cycle length of x -> odd_part(x+2k-1) from
 *            x=1). Computed by a scan over k, pruning with period <=
 *            ord_M(2), then simulating the cycle
 * Range:     u8 n <= 27, u16 n <= 2447, u32 n <= 8500, u64 n <= 8500,
 *            u128 n <= 8500, big any n
 * Validated: full, pass, 8500 terms through n = 8500 (2026-11-26)
 * Helpers:   powmod_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/powmod_u64.h"

static uint64_t *a179383_ks = 0;
static size_t a179383_cnt = 0, a179383_cap = 0;
static uint64_t a179383_next_k = 1;
static uint64_t a179383_rec = 0;

static uint64_t a179383_ord2(uint64_t M)
{
    /* multiplicative order of 2 modulo odd M > 1 */
    uint64_t phi = M, m = M;
    for (uint64_t d = 3; d * d <= m; d += 2) {
        if (m % d == 0) {
            while (m % d == 0) m /= d;
            phi = phi / d * (d - 1);
        }
    }
    if (m > 1) phi = phi / m * (m - 1);
    uint64_t t = phi, f = phi;
    for (uint64_t q = 2; q * q <= f; q++) {
        if (f % q == 0) {
            while (f % q == 0) f /= q;
            while (t % q == 0 && powmod_u64(2, t / q, M) == 1) t /= q;
        }
    }
    if (f > 1) {
        while (t % f == 0 && powmod_u64(2, t / f, M) == 1) t /= f;
    }
    return t;
}

static uint64_t a179383_phi(uint64_t M)
{
    uint64_t phi = M, m = M;
    for (uint64_t d = 3; d * d <= m; d += 2) {
        if (m % d == 0) {
            while (m % d == 0) m /= d;
            phi = phi / d * (d - 1);
        }
    }
    if (m > 1) phi = phi / m * (m - 1);
    return phi;
}

static uint64_t a179383_period(uint64_t M)
{
    uint64_t cur = 1, len = 0;
    do {
        uint64_t t = cur + M;
#if defined(__GNUC__)
        t >>= __builtin_ctzll(t);
#else
        while ((t & 1) == 0) t >>= 1;
#endif
        cur = t;
        ++len;
    } while (cur != 1);
    return len;
}

static void a179383_push(uint64_t k)
{
    if (a179383_cnt == a179383_cap) {
        a179383_cap = a179383_cap ? a179383_cap * 2 : 1024;
        a179383_ks = (uint64_t *)realloc(a179383_ks, a179383_cap * sizeof(uint64_t));
    }
    a179383_ks[a179383_cnt++] = k;
}

seq_t a(idx_t n)
{
    while (a179383_cnt < (size_t)n) {
        uint64_t k = a179383_next_k++;
        uint64_t M = 2 * k - 1;
        if (k == 1) {
            a179383_rec = 1;
            a179383_push(1);
            continue;
        }
        if (k - 1 <= a179383_rec) continue;
        if (a179383_phi(M) <= a179383_rec) continue;
        if (a179383_ord2(M) <= a179383_rec) continue;
        uint64_t L = a179383_period(M);
        if (L > a179383_rec) {
            a179383_rec = L;
            a179383_push(k);
        }
    }
    return (seq_t)a179383_ks[n - 1] * ((seq_t)2) - ((seq_t)1);
}
