/*
 * A345750  E.g.f.: Product_{k>=1} (1 + (exp(x) - 1)^k)^(1/k).
 * https://oeis.org/A345750
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} Stirling2(n,k)*b(k), where b = A168243
 *            (e.g.f. Product_{i>=1} (1+x^i)^(1/i)), b(0)=1, b(m) =
 *            Sum_{k=1..m} f(k)*b(m-k)*(m-1)!/(m-k)!, f(k) = Sum_{d|k}
 *            (-1)^(k/d-1)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 11, u64 n <= 18, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 18 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    int *f = (int *)malloc((N + 2) * sizeof(int));
    if (f == NULL) abort();
    for (size_t i = 0; i <= N; ++i) f[i] = 0;
    for (size_t i = 1; i <= N; ++i)
        for (size_t j = i; j <= N; j += i)
            f[j] += (((j / i) - 1) & 1) ? -1 : 1;

    seq_t *b = mem_new(seq_t, N + 1);
    seq_t *row = mem_new(seq_t, N + 1);
    b[0] = (seq_t)1;
    for (size_t i = 1; i <= N; ++i) {
        seq_t pos = (seq_t)0, neg = (seq_t)0, p = (seq_t)1;
        for (size_t k = 1; k <= i; ++k) {
            int fk = f[k];
            if (fk != 0) {
                seq_t t = b[i - k] * p;
                if (fk > 0) pos += t * (seq_t)fk;
                else neg += t * (seq_t)(-fk);
            }
            if (k < i) p = p * (seq_t)(i - k);
        }
        b[i] = pos - neg;
    }

    row[0] = (seq_t)1;
    for (size_t i = 1; i <= N; ++i) {
        for (size_t j = i; j >= 1; --j)
            row[j] = (seq_t)j * row[j] + row[j - 1];
        row[0] = (seq_t)0;
    }

    seq_t res = (seq_t)0;
    for (size_t k = 0; k <= N; ++k) res += row[k] * b[k];

    mem_free(row);
    mem_free(b);
    free(f);
    return res;
}
