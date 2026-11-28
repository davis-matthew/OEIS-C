/*
 * A340011  Irregular triangle read by rows T(n,k) in which row n lists n
 *          blocks, where the m-th block consists of the j-th row of triangle
 *          A127093 but with every term multiplied by A000041(m-1), where j =
 *          n - m + 1 and 1 <= m <= n.
 * https://oeis.org/A340011
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = A127093(j,k) * A000041(m-1), where n is the position in
 *            the flattened triangle: row r holds blocks m = 1..r, block m is
 *            row j = r-m+1 of A127093 (T(j,k) = k if k divides j, else 0),
 *            and each term is multiplied by the partition number p(m-1)
 * Range:     u8 n <= 805, u16 n <= 11451, u32 n <= 11480, u64 n <= 11480,
 *            u128 n <= 11480, big any n
 * Validated: full, pass, 11480 terms through n = 11480 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

/* SHARED_HELPER: partition number p(m) via Euler's pentagonal recurrence */
static seq_t part_num(idx_t m)
{
    seq_t *p = mem_new(seq_t, (size_t)m + 1);
    p[0] = 1;
    for (idx_t i = 1; i <= m; i++) {
        seq_t pos = 0, neg = 0;
        for (idx_t k = 1;; k++) {
            idx_t g1 = k * (3 * k - 1) / 2;
            if (g1 > i) break;
            idx_t g2 = g1 + k;
            if (k & 1) {
                pos += p[i - g1];
                if (g2 <= i) pos += p[i - g2];
            } else {
                neg += p[i - g1];
                if (g2 <= i) neg += p[i - g2];
            }
        }
        p[i] = pos - neg;
    }
    seq_t res = p[m];
    mem_free(p);
    return res;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t cum = 0, r = 1;
    while (cum + r * (r + 1) / 2 < n) {
        cum += r * (r + 1) / 2;
        r++;
    }
    idx_t o = n - cum - 1;
    idx_t m = 1, j = r;
    while (o >= j) {
        o -= j;
        m++;
        j--;
    }
    idx_t k = o + 1;
    if (j % k != 0) return 0;
    return (seq_t)k * part_num(m - 1);
}
