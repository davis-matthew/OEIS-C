/*
 * A145731  Conjectured integers m such that |A144912(2, p^m)| > 0 for all
 *          Mersenne prime exponents p > 7.
 * https://oeis.org/A145731
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- m is a term iff for every known Mersenne prime
 *            exponent p > 7, the binary expansion of p^m is not balanced
 *            (2*popcount(p^m) != bitlength(p^m)), i.e. A144912(2, p^m) != 0
 * Range:     u8 n <= 63, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static const uint32_t A145731_P[] = {
    13u,17u,19u,31u,61u,89u,107u,127u,521u,607u,1279u,2203u,2281u,3217u,4253u,4423u,
    9689u,9941u,11213u,19937u,21701u,23209u,44497u,86243u,110503u,132049u,216091u,
    756839u,859433u,1257787u,1398269u,2976221u,3021377u,6972593u,13466917u,20996011u,
    24036583u,25964951u,30402457u,32582657u,37156667u,42643801u,43112609u,
    57885161u,74207281u,77232917u,82589933u,136279841u
};
#define A145731_NP (sizeof(A145731_P) / sizeof(A145731_P[0]))

static int A145731_pop32(uint32_t x)
{
    int c = 0;
    while (x) { x &= x - 1; c++; }
    return c;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    size_t np = A145731_NP;
    uint32_t **num = (uint32_t **)malloc(np * sizeof(uint32_t *));
    size_t *len = (size_t *)malloc(np * sizeof(size_t));
    size_t *cap = (size_t *)malloc(np * sizeof(size_t));
    size_t k;
    for (k = 0; k < np; k++) {
        cap[k] = 16;
        num[k] = (uint32_t *)malloc(cap[k] * sizeof(uint32_t));
        num[k][0] = 1u;
        len[k] = 1;
    }
    idx_t count = 0;
    unsigned long long m = 0;
    for (;;) {
        m++;
        int bad = 0;
        for (k = 0; k < np; k++) {
            uint64_t carry = 0;
            size_t i;
            for (i = 0; i < len[k]; i++) {
                uint64_t t = (uint64_t)num[k][i] * A145731_P[k] + carry;
                num[k][i] = (uint32_t)t;
                carry = t >> 32;
            }
            if (carry) {
                if (len[k] == cap[k]) {
                    cap[k] *= 2;
                    num[k] = (uint32_t *)realloc(num[k], cap[k] * sizeof(uint32_t));
                }
                num[k][len[k]++] = (uint32_t)carry;
            }
            if (!bad) {
                long long pc = 0;
                for (i = 0; i < len[k]; i++) pc += A145731_pop32(num[k][i]);
                uint32_t top = num[k][len[k] - 1];
                int tb = 0;
                while (top) { tb++; top >>= 1; }
                long long bits = (long long)(len[k] - 1) * 32 + tb;
                if (2 * pc == bits) bad = 1;
            }
        }
        if (!bad) {
            count++;
            if (count == n) break;
        }
    }
    for (k = 0; k < np; k++) free(num[k]);
    free(num);
    free(len);
    free(cap);
    return (seq_t)m;
}
