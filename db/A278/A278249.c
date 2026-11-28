/*
 * A278249  Least number with the prime signature of A000123(n), the number of
 *          partitions of 2n into powers of 2.
 * https://oeis.org/A278249
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A046523(A000123(n)); A000123(n) = A000123(n-1) +
 *            A000123(floor(n/2)), A000123(0) = 1; A046523(m) = least number
 *            with the same prime signature as m
 * Range:     u8 n <= 18, u16 n <= 78, u32 n <= 321, u64 n <= 321,
 *            u128 n <= 321, big any n
 * Validated: full, pass, 322 terms through n = 321 (2026-11-26)
 * Helpers:   factor_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/factor_u64.h"

static seq_t A000123_a(idx_t n)
{
    size_t N = (size_t)n + 1;
    seq_t *m = mem_new(seq_t, N);
    m[0] = (seq_t)1;
    for (size_t k = 1; k < N; k++)
        m[k] = m[k - 1] + m[k / 2];
    seq_t r = m[N - 1];
    mem_free(m);
    return r;
}

static seq_t A046523_of(seq_t v)
{
    static const unsigned small_primes[32] = {
        2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53,
        59, 61, 67, 71, 73, 79, 83, 89, 97, 101, 103, 107, 109, 113, 127, 131};
    unsigned ex[64];
    size_t cnt = 0;

    if (v <= (seq_t)1)
        return (seq_t)1;

    seq_t hi = v / 4294967296ULL;
    if (hi < (seq_t)4294967296ULL) {
        uint64_t lo = (uint64_t)(v % 4294967296ULL);
        uint64_t x = (((uint64_t)hi) << 32) | lo;
        uint64_t pr[32], e[32];
        size_t c = 0;
        factor_u64(x, pr, e, &c);
        for (size_t i = 0; i < c && i < 32; i++)
            ex[cnt++] = (unsigned)e[i];
    } else {
        /* wider than 64 bits: trial division, leftover cofactor taken as prime */
        seq_t w = v;
        for (unsigned d = 2; d < 200000u; d++) {
            if ((seq_t)d * (seq_t)d > w)
                break;
            if (w % d == 0) {
                unsigned c = 0;
                while (w % d == 0) {
                    w /= d;
                    c++;
                }
                if (cnt < 64)
                    ex[cnt++] = c;
            }
        }
        if (w > (seq_t)1 && cnt < 64)
            ex[cnt++] = 1;
    }

    /* sort exponents descending */
    for (size_t i = 1; i < cnt; i++) {
        unsigned t = ex[i];
        size_t j = i;
        while (j > 0 && ex[j - 1] < t) {
            ex[j] = ex[j - 1];
            j--;
        }
        ex[j] = t;
    }

    seq_t res = (seq_t)1;
    for (size_t i = 0; i < cnt && i < 32; i++) {
        for (unsigned k = 0; k < ex[i]; k++)
            res *= (seq_t)small_primes[i];
    }
    return res;
}

seq_t a(idx_t n)
{
    return A046523_of(A000123_a(n));
}
