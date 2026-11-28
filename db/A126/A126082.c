/*
 * A126082  Binomial transform of A001113.
 * https://oeis.org/A126082
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, base
 * Formula:   a(n) = Sum_{k=0..n} binomial(n,k) * A001113(k+1), where
 *            A001113(j) is the j-th decimal digit of e (2,7,1,8,2,8,...)
 * Range:     u8 n <= 5, u16 n <= 13, u32 n <= 29, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 29 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static unsigned char *A001113_e_digits = NULL;
static idx_t A001113_e_have = 0;

static void A001113_e_compute(idx_t D)
{
    idx_t total = D + 40;
    uint64_t s = 0, N = 1;
    while (s * 30103ULL <= (uint64_t)(total + 10) * 100000ULL) {
        uint64_t k, lg;
        N++;
        k = N; lg = 0;
        while (k > 1) { k >>= 1; lg++; }
        s += lg;
    }
    uint32_t *r = (uint32_t *)malloc((size_t)(N + 1) * sizeof(uint32_t));
    unsigned char *d = (unsigned char *)malloc((size_t)(total + 1));
    for (uint64_t i = 0; i <= N; i++) r[i] = 1;
    d[0] = 2;
    for (idx_t j = 1; j < total; j++) {
        uint64_t carry = 0;
        for (uint64_t i = N; i >= 2; i--) {
            uint64_t x = (uint64_t)r[i] * 10ULL + carry;
            r[i] = (uint32_t)(x % i);
            carry = x / i;
        }
        d[j] = (unsigned char)carry;
    }
    free(r);
    free(A001113_e_digits);
    A001113_e_digits = d;
    A001113_e_have = D;
}

static unsigned A001113_a(idx_t n)
{
    if (n < 1) return 0;
    if (n > A001113_e_have) {
        idx_t D = n + 32;
        idx_t g = A001113_e_have + A001113_e_have / 2;
        if (g > D) D = g;
        A001113_e_compute(D);
    }
    return (unsigned)A001113_e_digits[n - 1];
}

seq_t a(idx_t n)
{
    seq_t sum = 0;
    seq_t c = 1;
    A001113_a(n + 1);
    for (idx_t k = 0; k <= n; k++) {
        sum += c * (seq_t)A001113_a(k + 1);
        if (k < n) {
            c = c * (seq_t)(n - k) / (seq_t)(k + 1);
        }
    }
    return sum;
}
