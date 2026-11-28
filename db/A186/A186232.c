/*
 * A186232  Row sums of A185249.
 * https://oeis.org/A186232
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k), where T(n,k) = Product_{1<=i<=j<=k}
 *            (n-k+i+j)/(i+j) if n-k is even, else 0 (row sums of A185249)
 * Range:     u8 n <= 7, u16 n <= 10, u32 n <= 14, u64 n <= 20, u128 n <= 28,
 *            big any n
 * Validated: full, pass, 101 terms through n = 100 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

static seq_t A186232_T(idx_t n, idx_t k, const int *spf, int *ex)
{
    if (((n - k) & 1ULL) != 0ULL)
        return (seq_t)0;
    if (k == 0)
        return (seq_t)1;

    int lim = (int)(2 * n);
    for (int i = 0; i <= lim; ++i)
        ex[i] = 0;

    int m = (int)(n - k);
    int kk = (int)k;
    for (int i = 1; i <= kk; ++i) {
        for (int j = i; j <= kk; ++j) {
            int x = m + i + j;
            while (x > 1) {
                int p = spf[x];
                ex[p]++;
                x /= p;
            }
            x = i + j;
            while (x > 1) {
                int p = spf[x];
                ex[p]--;
                x /= p;
            }
        }
    }

    seq_t r = 1;
    for (int p = 2; p <= lim; ++p) {
        for (int e = ex[p]; e > 0; --e)
            r *= (seq_t)p;
    }
    return r;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)1;

    int lim = (int)(2 * n);
    int *spf = (int *)malloc(sizeof(int) * (size_t)(lim + 1));
    int *ex = (int *)malloc(sizeof(int) * (size_t)(lim + 1));
    for (int i = 0; i <= lim; ++i)
        spf[i] = 0;
    for (int i = 2; i <= lim; ++i) {
        if (spf[i] == 0) {
            for (int j = i; j <= lim; j += i)
                if (spf[j] == 0)
                    spf[j] = i;
        }
    }

    seq_t sum = 0;
    for (idx_t k = 0; k <= n; ++k)
        sum += A186232_T(n, k, spf, ex);

    free(spf);
    free(ex);
    return sum;
}
