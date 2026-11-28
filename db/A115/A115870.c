/*
 * A115870  Terms at odd positions of A115869.
 * https://oeis.org/A115870
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A115869(2n-1); A115869(N) = smallest m < N with m*i = N X
 *            i (carryless product) for some i >= 1, else 0; computed by
 *            search over i <= 16N
 * Range:     u8 n <= 2, u16 n <= 32, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline seq_t A115869_clmul(seq_t a, idx_t b)
{
    seq_t res = 0;
    unsigned shift = 0;
    while (b) {
        if (b & 1) {
            res ^= a << shift;
        }
        b >>= 1;
        ++shift;
    }
    return res;
}

static seq_t A115869_a(idx_t n)
{
    if (n <= 1)
        return 0;

    seq_t n_seq = (seq_t)n;
    seq_t best = 0;
    idx_t limit = n * 16;
    for (idx_t i = 1; i <= limit; ++i) {
        seq_t rhs = A115869_clmul(n_seq, i);
        seq_t i_seq = (seq_t)i;
        if (rhs % i_seq != 0)
            continue;
        seq_t m = rhs / i_seq;
        if (m == 0 || m >= n_seq)
            continue;
        if (best == 0 || m < best)
            best = m;
        if (best == 1)
            break;
    }
    return best;
}

seq_t a(idx_t n)
{
    return A115869_a(2 * n - 1);
}
