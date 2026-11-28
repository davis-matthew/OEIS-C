/*
 * A369449  a(n) = A003415(gcd(A003415(n), A276086(n))), where A003415 is the
 *          arithmetic derivative and A276086 is the primorial base
 *          exp-function.
 * https://oeis.org/A369449
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A003415(g), g = gcd(A003415(n), A276086(n)) = Prod_k prime(k+1)^min(v(A003415(n)), d_k)
 *            for the primorial-base digits d_k of n (exact; a(0) = 0, a(1) = A003415(2) = 1)
 * Range:     u8 n <= 374, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const unsigned A369449_pr[20] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71};

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N <= 1) return (seq_t)N;
    /* arithmetic derivative of n */
    unsigned __int128 dn = 0;
    uint64_t t = N;
    for (uint64_t p = 2; p * p <= t; ++p)
        if (t % p == 0) { unsigned e = 0; while (t % p == 0) { ++e; t /= p; } dn += (unsigned __int128)e * (N / p); }
    if (t > 1) dn += N / t;
    /* g = gcd(dn, A276086(n)), with its factorization */
    unsigned __int128 g = 1;
    unsigned gp[20], ge[20];
    int c = 0;
    uint64_t r = N;
    for (int k = 0; r; k++) {
        unsigned d = (unsigned)(r % A369449_pr[k]);
        r /= A369449_pr[k];
        unsigned e = 0;
        unsigned __int128 x = dn;
        while (e < d && x % A369449_pr[k] == 0) { x /= A369449_pr[k]; e++; }
        if (e) { gp[c] = A369449_pr[k]; ge[c] = e; c++; for (unsigned j = 0; j < e; j++) g *= A369449_pr[k]; }
    }
    unsigned __int128 res = 0;
    for (int i = 0; i < c; i++) res += (unsigned __int128)ge[i] * (g / gp[i]);
    return (seq_t)res;
}
