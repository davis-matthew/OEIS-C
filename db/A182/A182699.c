/*
 * A182699  Number of emergent parts in all partitions of n.
 * https://oeis.org/A182699
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A006128(n) - A006128(n-1) - A000041(n), n >= 1; a(0) = 0,
 *            where A006128(n) = Sum_{m=1..n} d(m)*p(n-m)
 * Range:     u8 n <= 17, u16 n <= 42, u32 n <= 123, u64 n <= 403,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    size_t N = (size_t)n;
    seq_t *p = mem_new(seq_t, N + 1);
    unsigned int *d = (unsigned int *)calloc(N + 1, sizeof(unsigned int));
    for (size_t i = 1; i <= N; i++)
        for (size_t j = i; j <= N; j += i) d[j]++;
    p[0] = (seq_t)1;
    for (size_t m = 1; m <= N; m++) {
        seq_t pos = 0, neg = 0;
        for (size_t k = 1;; k++) {
            size_t g1 = k * (3 * k - 1) / 2;
            if (g1 > m) break;
            size_t g2 = k * (3 * k + 1) / 2;
            if (k & 1) {
                pos += p[m - g1];
                if (g2 <= m) pos += p[m - g2];
            } else {
                neg += p[m - g1];
                if (g2 <= m) neg += p[m - g2];
            }
        }
        p[m] = pos - neg;
    }
    /* sum of d(m)*(p(n-m) - p(n-1-m)) for m=1..n, with p(-1)=0 */
    seq_t pos = 0, neg = 0;
    for (size_t m = 1; m <= N; m++) {
        seq_t diff_pos = p[N - m];
        seq_t sub = (N - m >= 1) ? p[N - m - 1] : (seq_t)0;
        /* diff_pos >= sub since p is nondecreasing */
        pos += (seq_t)d[m] * (diff_pos - sub);
    }
    (void)neg;
    seq_t result = pos - p[N];
    free(d);
    mem_free(p);
    return result;
}
