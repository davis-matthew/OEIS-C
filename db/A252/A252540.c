/*
 * A252540  Numbers k such that A000593(A146076(k)) = k. (A000593(n) is the
 *          sum of the odd divisors of n; A146076(n) is the sum of the even
 *          divisors of n.)
 * https://oeis.org/A252540
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   search: a(n) = n-th k with A000593(A146076(k)) = k; k = 2^e*m (m
 *            odd), sigma_odd(2*sigma(2^(e-1)m)) = sigma(odd part of
 *            (2^e-1)*sigma(m)); m=1 gives 2^e with 2^e-1 prime; m>1 searched
 *            up to 2^24
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 10, u128 n <= 10,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 10 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

#define A252540_LIM (1u << 24)

static uint64_t A252540_terms[128];
static int A252540_cnt = 0;
static int A252540_done = 0;

static uint64_t A252540_sigma_small(uint64_t x)
{
    uint64_t res = 1;
    for (uint64_t p = 2; p * p <= x; p += (p == 2 ? 1 : 2)) {
        if (x % p == 0) {
            uint64_t s = 1, pw = 1;
            while (x % p == 0) {
                x /= p;
                pw *= p;
                s += pw;
            }
            res *= s;
        }
    }
    if (x > 1) res *= (1 + x);
    return res;
}

static void A252540_build(void)
{
    uint32_t half = A252540_LIM >> 1;
    uint32_t *sig = (uint32_t *)calloc((size_t)half + 2, sizeof(uint32_t));
    uint32_t d, m;
    int e, i, j;
    if (sig) {
        for (d = 1; d <= half; d += 2)
            for (m = d; m <= half; m += 2 * d)
                sig[m] += d;
        for (e = 1; e <= 24; e++) {
            uint64_t mers = ((uint64_t)1 << e) - 1;
            for (m = 3; ((uint64_t)m << e) <= A252540_LIM; m += 2) {
                uint64_t n = (uint64_t)m << e;
                uint64_t X = mers * sig[m];
                while ((X & 1) == 0) X >>= 1;
                if (X >= n) continue;
                if (A252540_sigma_small(X) == n && A252540_cnt < 120)
                    A252540_terms[A252540_cnt++] = n;
            }
        }
        free(sig);
    }
    for (e = 2; e <= 62; e++) {
        uint64_t mers = ((uint64_t)1 << e) - 1;
        if (is_prime_u64(mers) && A252540_cnt < 127)
            A252540_terms[A252540_cnt++] = (uint64_t)1 << e;
    }
    for (i = 1; i < A252540_cnt; i++) {
        uint64_t v = A252540_terms[i];
        j = i - 1;
        while (j >= 0 && A252540_terms[j] > v) {
            A252540_terms[j + 1] = A252540_terms[j];
            j--;
        }
        A252540_terms[j + 1] = v;
    }
    A252540_done = 1;
}

seq_t a(idx_t n)
{
    if (!A252540_done) A252540_build();
    if (n < 1 || n > (idx_t)A252540_cnt) return (seq_t)0;
    return (seq_t)A252540_terms[n - 1];
}
