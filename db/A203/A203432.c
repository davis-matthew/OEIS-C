/*
 * A203432  a(n) = A203430(n)/A000178(n) where A000178=(superfactorials).
 * https://oeis.org/A203432
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A203430(n)/A000178(n) = Product_{1<=i<j<=n}
 *            (floor(3j/2)-floor(3i/2))/(j-i)
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 11, u64 n <= 15, u128 n <= 21,
 *            big any n
 * Validated: full, pass, 100 terms through n = 100 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static void A203432_addf(int *ex, unsigned long long m, int s)
{
    unsigned long long p;
    for (p = 2; p * p <= m; p++) {
        while (m % p == 0) {
            ex[p] += s;
            m /= p;
        }
    }
    if (m > 1) ex[m] += s;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    unsigned long long N = (unsigned long long)n;
    unsigned long long maxv = 3 * N / 2 + 2;
    int *ex = (int *)calloc((size_t)maxv + 1, sizeof(int));
    unsigned long long i, j, p;
    for (j = 2; j <= N; j++) {
        for (i = 1; i < j; i++) {
            unsigned long long d = (3 * j / 2) - (3 * i / 2);
            A203432_addf(ex, d, 1);
            A203432_addf(ex, j - i, -1);
        }
    }
    seq_t result = (seq_t)1;
    for (p = 2; p <= maxv; p++) {
        int e = ex[p];
        while (e > 0) {
            result *= (seq_t)p;
            e--;
        }
    }
    free(ex);
    return result;
}
