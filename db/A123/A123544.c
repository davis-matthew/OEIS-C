/*
 * A123544  Number of connected labeled 2-regular relations of order n.
 * https://oeis.org/A123544
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   E.g.f. C(x) = log(B(x)), B(x) = 1 + Sum_{k>0} A001499(k)*x^k/k!;
 *            with b(k)=A001499(k): a(n) = b(n) - Sum_{k=1..n-1}
 *            binomial(n-1,k-1)*a(k)*b(n-k), a(0)=a(1)=0; b(n) =
 *            n*(n-1)*b(n-1) + n*(n-1)^2/2*b(n-2), b(0)=1, b(1)=0
 * Range:     u8 n <= 4, u16 n <= 5, u32 n <= 8, u64 n <= 13, u128 n <= 21,
 *            big any n
 * Validated: full, pass, 49 terms through n = 48 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n < 2) return 0;
    long long N = (long long)n;
    seq_t *b = mem_new(seq_t, N + 1);
    seq_t *c = mem_new(seq_t, N + 1);
    seq_t *row = mem_new(seq_t, N + 1);
    b[0] = 1;
    b[1] = 0;
    for (long long i = 2; i <= N; i++) {
        seq_t iv = (seq_t)i;
        seq_t im1 = iv - 1;
        b[i] = iv * im1 * b[i - 1] + (iv * im1 * im1 / 2) * b[i - 2];
    }
    c[0] = 0;
    c[1] = 0;
    /* row holds C(m-1, j), j = 0..m-1; start with m = 1 -> C(0,0) */
    row[0] = 1;
    for (long long m = 1; m <= N; m++) {
        if (m >= 2) {
            seq_t s = 0;
            for (long long k = 1; k <= m - 1; k++) {
                s += row[k - 1] * c[k] * b[m - k];
            }
            c[m] = b[m] - s;
        }
        /* update row from C(m-1,.) to C(m,.) */
        row[m] = 1;
        for (long long j = m - 1; j >= 1; j--) {
            row[j] = row[j] + row[j - 1];
        }
    }
    seq_t res = c[N];
    mem_free(b);
    mem_free(c);
    mem_free(row);
    return res;
}
