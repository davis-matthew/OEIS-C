/*
 * A178855  Partial sums of A033485.
 * https://oeis.org/A178855
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{k=1..n} A033485(k), where A033485(1) = 1, A033485(k)
 *            = A033485(k-1) + A033485(floor(k/2))
 * Range:     u8 n <= 13, u16 n <= 52, u32 n <= 342, u64 n <= 4506,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static seq_t *b = NULL;   /* A033485 terms, 1-based */
    static seq_t *s = NULL;   /* partial sums */
    static idx_t cap = 0;
    static idx_t last = 0;

    if (n == 0)
        return (seq_t)0;

    if (n >= cap) {
        size_t newcap = (size_t)n + 1;
        seq_t *pb, *ps;
        if (b) {
            pb = mem_resize(seq_t, b, newcap);
            if (!pb) return (seq_t)0;
            b = pb;
            ps = mem_resize(seq_t, s, newcap);
            if (!ps) return (seq_t)0;
            s = ps;
        } else {
            pb = mem_new(seq_t, newcap);
            if (!pb) return (seq_t)0;
            ps = mem_new(seq_t, newcap);
            if (!ps) return (seq_t)0;
            b = pb;
            s = ps;
        }
        cap = (idx_t)newcap;
    }

    if (last == 0) {
        b[1] = (seq_t)1;
        s[1] = (seq_t)1;
        last = 1;
    }

    for (idx_t i = last + 1; i <= n; ++i) {
        b[i] = b[i - 1] + b[i / 2];
        s[i] = s[i - 1] + b[i];
    }
    if (n > last)
        last = n;

    return s[n];
}
