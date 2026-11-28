/*
 * A337564  Number of sequences of length 2*n covering an initial interval of
 *          positive integers and splitting into n maximal runs.
 * https://oeis.org/A337564
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A005649(n-1)*binomial(2*n-1,n-1) for n > 0, a(0) = 1;
 *            A005649(m) = Sum_{k=0..m} (k+1)*T(m,k), T(0,0)=1, T(m,0)=0 for
 *            m>0, T(m,k) = k*(T(m-1,k-1)+T(m-1,k))
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 8, u64 n <= 13, u128 n <= 23,
 *            big any n
 * Validated: full, pass, 201 terms through n = 200 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/gcd.h"
#include "../utils/mem.h"

static seq_t A005649_a(idx_t m) {
    seq_t *row = mem_new(seq_t, (size_t)m + 2);
    idx_t i, k;
    seq_t s = 0;
    row[0] = 1;
    for (i = 1; i <= m; i++) {
        for (k = i; k >= 1; k--) {
            row[k] = (seq_t)k * (row[k - 1] + row[k]);
        }
        row[0] = 0;
    }
    for (k = 0; k <= m; k++) {
        s += ((seq_t)k + 1) * row[k];
    }
    mem_free(row);
    return s;
}

seq_t a(idx_t n) {
    if (n == 0) return 1;
    seq_t big = (seq_t)2 * (seq_t)n - 1;
    seq_t c = 1;
    idx_t i;
    for (i = 1; i + 1 <= n; i++) {
        seq_t num = big - (seq_t)i + 1;
        seq_t d = (seq_t)i;
        seq_t g = gcd(c, d);
        c = (c / g) * (num / (d / g));
    }
    return A005649_a(n - 1) * c;
}
