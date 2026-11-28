/*
 * A383302  a(n) = 1 if A276086(A276086(n)) is a multiple of
 *          A276086(A003415(n)), otherwise 0, where A003415 is the arithmetic
 *          derivative, and A276086 is the primorial base exp-function.
 * https://oeis.org/A383302
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [A276086(A003415(n)) | A276086(A276086(n))] = [every primorial-base digit of
 *            A003415(n) is <= the same digit of A276086(n)]; those digits only need A276086(n) mod a
 *            primorial above A003415(n)
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const uint64_t A383302_pr[30] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97,101,103,107,109,113};

static uint64_t A383302_mulmod(uint64_t x, uint64_t y, uint64_t m) { return (uint64_t)((unsigned __int128)x * y % m); }

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    /* d = A003415(n) */
    unsigned __int128 d = 0;
    if (N > 1) {
        uint64_t t = N;
        for (uint64_t p = 2; p * p <= t; ++p)
            if (t % p == 0) { unsigned e = 0; while (t % p == 0) { ++e; t /= p; } d += (unsigned __int128)e * (N / p); }
        if (t > 1) d += N / t;
    }
    if (d == 0) return 1;
    /* L primes with primorial P > d */
    int L = 0;
    unsigned __int128 P = 1;
    while (P <= d) P *= A383302_pr[L++];
    /* x = A276086(n) mod P (P < 2^64 for the d that occur) */
    uint64_t M = (uint64_t)P, x = 1 % M, r = N;
    for (int k = 0; r; k++) {
        uint64_t dg = r % A383302_pr[k];
        r /= A383302_pr[k];
        for (uint64_t j = 0; j < dg; j++) x = A383302_mulmod(x, A383302_pr[k] % M, M);
    }
    for (int k = 0; k < L; k++) {
        uint64_t dx = x % A383302_pr[k], dd = (uint64_t)(d % A383302_pr[k]);
        if (dd > dx) return 0;
        x /= A383302_pr[k]; d /= A383302_pr[k];
    }
    return 1;
}
