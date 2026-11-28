/*
 * A187219  Number of partitions of n that do not contain parts less than the
 *          smallest part of the partitions of n-1.
 * https://oeis.org/A187219
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = p(n) - p(n-1) for n >= 2, a(1) = 1, where p = A000041
 *            (Euler pentagonal recurrence, p(0)=1)
 * Range:     u8 n <= 23, u16 n <= 55, u32 n <= 151, u64 n <= 465,
 *            u128 n <= 1565, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A187219_p = NULL;
static idx_t A187219_len = 0; /* number of computed entries */
static idx_t A187219_cap = 0;

seq_t a(idx_t n)
{
    if (n <= 1)
        return (seq_t)1;

    if (n + 1 > A187219_cap) {
        idx_t cap = A187219_cap ? A187219_cap : 64;
        while (cap < n + 1)
            cap *= 2;
        seq_t *np = mem_resize(seq_t, A187219_p, (size_t)cap);
        if (!np)
            abort();
        A187219_p = np;
        A187219_cap = cap;
    }
    if (A187219_len == 0) {
        A187219_p[0] = (seq_t)1;
        A187219_len = 1;
    }
    while (A187219_len <= n) {
        idx_t m = A187219_len;
        seq_t pos = 0, neg = 0;
        for (idx_t k = 1;; k++) {
            idx_t g1 = k * (3 * k - 1) / 2;
            if (g1 > m)
                break;
            idx_t g2 = k * (3 * k + 1) / 2;
            if (k & 1) {
                pos += A187219_p[m - g1];
                if (g2 <= m)
                    pos += A187219_p[m - g2];
            } else {
                neg += A187219_p[m - g1];
                if (g2 <= m)
                    neg += A187219_p[m - g2];
            }
        }
        A187219_p[m] = pos - neg;
        A187219_len++;
    }
    return A187219_p[n] - A187219_p[n - 1];
}
