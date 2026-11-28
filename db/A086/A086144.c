/*
 * A086144  a(n) = 2*A071640(n) - n.
 * https://oeis.org/A086144
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = 2*A071640(n) - n, where A071640(n) = Sum_{i=1..n}
 *            A040051(i) and A040051(i) = p(i) mod 2 (pentagonal recurrence
 *            mod 2)
 * Range:     i8 n <= 90, i16 n <= 90, i32 n <= 90, i64 n <= 90, i128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t A071640_a(idx_t n)
{
    static seq_t *par = NULL;
    static seq_t *sum = NULL;
    static idx_t size = 0;

    if (n >= size) {
        idx_t new_size = n + 1;
        seq_t *p2 = mem_resize(seq_t, par, new_size);
        if (!p2) return 0;
        par = p2;
        seq_t *s2 = mem_resize(seq_t, sum, new_size);
        if (!s2) return 0;
        sum = s2;
        for (idx_t i = size; i <= n; ++i) {
            if (i == 0) {
                par[0] = 1;
                sum[0] = 0;
                continue;
            }
            unsigned v = 0;
            for (idx_t k = 1; ; ++k) {
                idx_t g1 = k * (3 * k - 1) / 2;
                if (g1 > i) break;
                v ^= (unsigned)(par[i - g1] & 1);
                idx_t g2 = k * (3 * k + 1) / 2;
                if (g2 <= i) v ^= (unsigned)(par[i - g2] & 1);
            }
            par[i] = (seq_t)(v & 1);
            sum[i] = sum[i - 1] + par[i];
        }
        size = new_size;
    }
    return sum[n];
}

seq_t a(idx_t n)
{
    return (seq_t)2 * A071640_a(n) - (seq_t)n;
}
