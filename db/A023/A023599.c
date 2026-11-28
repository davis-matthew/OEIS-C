/*
 * A023599  Convolution of A023532 and composite numbers.
 * https://oeis.org/A023599
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A023532(n-k+1) * c(k), where c(k) is the
 *            k-th composite number (4,6,8,9,...) and A023532(m) = 0 if 8m+9
 *            is a perfect square, else 1
 * Range:     u8 n <= 19, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>

static int A023532_is_sq(uint64_t v)
{
    uint64_t s = (uint64_t)sqrt((double)v);
    while (s * s > v) s--;
    while ((s + 1) * (s + 1) <= v) s++;
    return s * s == v;
}

static int A023532_a(uint64_t j)
{
    return A023532_is_sq(8 * j + 9) ? 0 : 1;
}

seq_t a(idx_t n)
{
    uint64_t L = 2 * (uint64_t)n + 20;
    unsigned char *comp = (unsigned char *)calloc(L + 1, 1);
    uint64_t i, m;
    for (i = 2; i * i <= L; i++) {
        if (!comp[i]) {
            for (m = i * i; m <= L; m += i) comp[m] = 1;
        }
    }
    seq_t sum = 0;
    uint64_t k = 0;
    for (m = 4; m <= L && k < (uint64_t)n; m++) {
        if (comp[m]) {
            k++;
            uint64_t j = (uint64_t)n - k + 1;
            if (A023532_a(j)) sum += (seq_t)m;
        }
    }
    free(comp);
    return sum;
}
