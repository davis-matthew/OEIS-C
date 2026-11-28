/*
 * A388007  a(n) = Sum_{j=1..A066272(n)} (A066417(n) mod d_j), where d_j are
 *          the antidivisors of n.
 * https://oeis.org/A388007
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{antidivisors d of n} (S mod d), where S = A066417(n)
 *            = sum of the antidivisors of n. Antidivisors are found by an
 *            O(n) scan
 * Range:     u8 n <= 136, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static int is_antidiv_a388007(idx_t n, idx_t d)
{
    if (d & 1ULL) {
        return ((2 * n - 1) % d == 0) || ((2 * n + 1) % d == 0);
    }
    return (n % d) == (d >> 1);
}

seq_t a(idx_t n)
{
    seq_t S = 0;
    seq_t r = 0;
    idx_t d;
    if (n < 3) return 0;
    for (d = 2; d < n; d++) {
        if (is_antidiv_a388007(n, d)) S += (seq_t)d;
    }
    for (d = 2; d < n; d++) {
        if (is_antidiv_a388007(n, d)) r += S % (seq_t)d;
    }
    return r;
}
