/*
 * A369961  a(n) = 1 if gcd(n, A003415(n)) is equal to gcd(n, A276086(n)),
 *          otherwise 0, where A003415 is the arithmetic derivative, and
 *          A276086 is the primorial base exp-function.
 * https://oeis.org/A369961
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [gcd(n, A003415(n)) == gcd(n, A276086(n))]; gcd(n, A276086(n)) =
 *            Prod_k prime(k+1)^min(v(n), d_k) for the primorial-base digits d_k of n (exact)
 * Range:     u8 n <= 100000, u16 n <= 100000, u32 n <= 100000,
 *            u64 n <= 100000, u128 n <= 100000, big any n
 * Validated: full, pass, 100001 terms through n = 100000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const unsigned A369961_pr[20] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71};

static unsigned __int128 A369961_gcd(unsigned __int128 x, unsigned __int128 y)
{
    while (y) { unsigned __int128 t = x % y; x = y; y = t; }
    return x;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N == 0) return 0;                       /* gcd(0,0) = 0 != gcd(0,1) = 1 */
    unsigned __int128 dn = 0;
    uint64_t t = N;
    for (uint64_t p = 2; p * p <= t; ++p)
        if (t % p == 0) { unsigned e = 0; while (t % p == 0) { ++e; t /= p; } dn += (unsigned __int128)e * (N / p); }
    if (t > 1) dn += N / t;
    unsigned __int128 gn = A369961_gcd(N, dn), gp = 1;
    uint64_t r = N;
    for (int k = 0; r; k++) {
        unsigned d = (unsigned)(r % A369961_pr[k]);
        r /= A369961_pr[k];
        uint64_t x = N;
        for (unsigned e = 0; e < d && x % A369961_pr[k] == 0; e++) { x /= A369961_pr[k]; gp *= A369961_pr[k]; }
    }
    return gn == gp ? 1 : 0;
}
