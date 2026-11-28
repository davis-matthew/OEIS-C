/*
 * A369039  Denominator of ratio A003415(n) / A003415(A276086(n)), where
 *          A003415 is the arithmetic derivative and A276086 is the primorial
 *          base exp-function.
 * https://oeis.org/A369039
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac, easy
 * Formula:   a(n) = A003415(A276086(n)) / gcd(A003415(n), A003415(A276086(n)));
 *            A276086(n) and its derivative are formed exactly in a bignum
 * Range:     u8 n <= 16, u16 n <= 58, u32 n <= 388, u64 n <= 2306,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/bignum.h"

static const unsigned A369039_pr[20] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71};

static unsigned __int128 A369039_deriv(uint64_t n)
{
    if (n <= 1) return 0;
    unsigned __int128 res = 0;
    uint64_t t = n;
    for (uint64_t p = 2; p * p <= t; ++p)
        if (t % p == 0) { unsigned e = 0; while (t % p == 0) { ++e; t /= p; } res += (unsigned __int128)e * (n / p); }
    if (t > 1) res += n / t;
    return res;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, r = N;
    unsigned dig[20];
    int len = 0;
    for (int k = 0; r; k++) { dig[k] = (unsigned)(r % A369039_pr[k]); r /= A369039_pr[k]; len = k + 1; }
    unsigned __int128 dn = A369039_deriv(N);
    if (dn == 0) return 1;
    bn M = {0}, dm = {0}, t = {0}, g = {0}, q = {0}, rem = {0};
    bn_set_u64(&M, 1);
    for (int k = 0; k < len; k++) for (unsigned j = 0; j < dig[k]; j++) bn_mul_u32(&M, A369039_pr[k]);
    bn_set_u64(&dm, 0);
    for (int k = 0; k < len; k++) if (dig[k]) {
        bn_copy(&t, &M); bn_divmod_u32(&t, A369039_pr[k]); bn_mul_u32(&t, dig[k]); bn_add(&dm, &dm, &t);
    }
    bn_set_u128(&t, dn);
    bn_gcd(&g, &dm, &t);
    bn_divmod(&q, &rem, &dm, &g);
    seq_t res = bn_to_seq(&q);
    bn_free(&M); bn_free(&dm); bn_free(&t); bn_free(&g); bn_free(&q); bn_free(&rem);
    return res;
}
