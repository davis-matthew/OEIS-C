/*
 * A392237  Number of maximal irredundant sets in the n-double cone graph.
 * https://oeis.org/A392237
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A286954(n)^2 + 1, where A286954(n) = A286954(n-2) +
 *            A286954(n-3) + A286954(n-4) + A286954(n-5) - A286954(n-7) -
 *            2*A286954(n-8) - A286954(n-9) + 2*A286954(n-10) + A286954(n-11)
 *            - A286954(n-14) for n > 14; initial values A286954(1..14) = 0,
 *            2, 3, 6, 10, 11, 14, 14, 30, 62, 66, 99, 143, 212
 * Range:     u8 n <= 8, u16 n <= 14, u32 n <= 28, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 32 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A286954_a(idx_t n)
{
    static const int init[15] = {0, 0, 2, 3, 6, 10, 11, 14, 14, 30, 62, 66, 99, 143, 212};
    if (n < 1) return (seq_t)0;
    if (n <= 14) return (seq_t)init[(int)n];
    size_t cap = (size_t)n + 1;
    seq_t *c = mem_new(seq_t, cap);
    for (int i = 1; i <= 14; ++i) c[i] = (seq_t)init[i];
    for (size_t i = 15; i <= (size_t)n; ++i) {
        seq_t pos = c[i - 2] + c[i - 3];
        pos += c[i - 4];
        pos += c[i - 5];
        pos += (c[i - 10] << 1);
        pos += c[i - 11];
        seq_t val = pos;
        val -= c[i - 7];
        val -= (c[i - 8] << 1);
        val -= c[i - 9];
        val -= c[i - 14];
        c[i] = val;
    }
    seq_t r = c[(size_t)n];
    mem_free(c);
    return r;
}

seq_t a(idx_t n)
{
    seq_t v = A286954_a(n);
    return v * v + 1;
}
