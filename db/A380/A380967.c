/*
 * A380967  a(n) is the largest number in row n of A380920.
 * https://oeis.org/A380967
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = max_k T(n,k), T(n,k) by iterating b <- i*b/floor(i*b) from b = n/k, skipping the
 *            steps where b does not change (b = c/d, e = c-d: next change at i' = max(i, ceil(d/e)),
 *            q = floor(i'e/d), r = i'e mod d; T = i'+1 if r = 0, else b <- i'c/(d(i'+q)));
 *            the state moves from 64-bit integers to bignums when it outgrows 2^40
 * Range:     u8 n <= 12, u16 n <= 40, u32 n <= 78, u64 n <= 162,
 *            u128 n <= 315, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/bignum.h"

static uint64_t A380967_g(uint64_t x, uint64_t y) { while (y) { uint64_t t = x % y; x = y; y = t; } return x; }

/* T(n,k) into res (exact) */
static void A380967_T(bn *res, uint64_t n, uint64_t k)
{
    uint64_t g = A380967_g(n, k), c = n / g, d = k / g, i = 1;
    if (c == d) { bn_set_u64(res, 1); return; }
    unsigned __int128 nn, nd;
    for (;;) {                                  /* c, d, i < 2^40: all products fit 128 bits */
        uint64_t e = c - d, ip = (d + e - 1) / e;
        if (ip < i) ip = i;
        unsigned __int128 t = (unsigned __int128)ip * e;
        unsigned __int128 q = t / d, r = t % d;
        if (r == 0) { bn_set_u64(res, ip + 1); return; }
        nn = (unsigned __int128)ip * c; nd = (unsigned __int128)d * ((unsigned __int128)ip + q);
        unsigned __int128 x = nn, y = nd;
        while (y) { unsigned __int128 z = x % y; x = y; y = z; }
        nn /= x; nd /= x;
        i = ip + 1;
        if ((nn >> 40) || (nd >> 40) || (i >> 40)) break;
        c = (uint64_t)nn; d = (uint64_t)nd;
    }
    bn C = {0}, Dd = {0}, I = {0}, E = {0}, IP = {0}, T = {0}, Q = {0}, R = {0}, N = {0}, M = {0}, G = {0}, X = {0};
    bn_set_u128(&C, nn); bn_set_u128(&Dd, nd); bn_set_u64(&I, i);
    for (;;) {
        bn_sub(&E, &C, &Dd);
        bn_add(&T, &Dd, &E); bn_sub_u64(&T, 1);
        bn_divmod(&IP, &R, &T, &E);                    /* ceil(d/e) */
        if (bn_cmp(&IP, &I) < 0) bn_copy(&IP, &I);
        bn_mul(&T, &IP, &E);
        bn_divmod(&Q, &R, &T, &Dd);
        if (bn_is_zero(&R)) { bn_copy(res, &IP); bn_add_u64(res, 1); break; }
        bn_mul(&N, &IP, &C);
        bn_add(&X, &IP, &Q); bn_mul(&M, &Dd, &X);
        bn_gcd(&G, &N, &M);
        bn_divmod(&C, &R, &N, &G); bn_divmod(&Dd, &R, &M, &G);
        bn_copy(&I, &IP); bn_add_u64(&I, 1);
    }
    bn_free(&C); bn_free(&Dd); bn_free(&I); bn_free(&E); bn_free(&IP); bn_free(&T);
    bn_free(&Q); bn_free(&R); bn_free(&N); bn_free(&M); bn_free(&G); bn_free(&X);
}

seq_t a(idx_t n)
{
    bn best = {0}, t = {0};
    bn_set_u64(&best, 0);
    for (uint64_t k = 1; k <= (uint64_t)n; k++) {
        A380967_T(&t, (uint64_t)n, k);
        if (bn_cmp(&t, &best) > 0) bn_copy(&best, &t);
    }
    seq_t res = bn_to_seq(&best);
    bn_free(&best); bn_free(&t);
    return res;
}
