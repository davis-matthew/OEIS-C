/*
 * A324184  a(n) = sigma(A163511(n)).
 * https://oeis.org/A324184
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sigma(A163511(n)); A163511(n) = p(r) * Product_{i=1..r}
 *            p(i)^(g_i), where r = popcount(n) and g_i is the number of 0
 *            bits just below the i-th lowest set bit of n. sigma is computed
 *            from the exponents, since it is multiplicative. a(0) = 1
 * Range:     u8 n <= 32, u16 n <= 258, u32 n <= 8206, u64 n <= 16383,
 *            u128 n <= 16383, big any n
 * Validated: full, pass, 16384 terms through n = 16383 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A324184_sigma_pp(uint64_t p, unsigned e)
{
    seq_t term = 1, pw = 1;
    unsigned k;
    for (k = 0; k < e; k++) {
        pw *= (seq_t)p;
        term += pw;
    }
    return term;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;

    uint64_t primes[64];
    unsigned exps[64];
    unsigned cnt = 0;
    uint64_t c;
    for (c = 2; cnt < 64; c++) {
        int ok = 1;
        unsigned j;
        for (j = 0; j < cnt && primes[j] * primes[j] <= c; j++) {
            if (c % primes[j] == 0) { ok = 0; break; }
        }
        if (ok) primes[cnt++] = c;
    }

    unsigned r = 0;
    unsigned zeros = 0;
    uint64_t t = (uint64_t)n;
    while (t) {
        if (t & 1ULL) {
            exps[r++] = zeros;
            zeros = 0;
        } else {
            zeros++;
        }
        t >>= 1;
    }
    exps[r - 1] += 1;

    seq_t result = 1;
    unsigned i;
    for (i = 0; i < r; i++) {
        if (exps[i]) result *= A324184_sigma_pp(primes[i], exps[i]);
    }
    return result;
}
