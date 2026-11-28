/*
 * A265369  Self-inverse permutation of nonnegative integers: a(n) =
 *          A057889(A263273(A057889(n))).
 * https://oeis.org/A265369
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A057889(A263273(A057889(n))), where A057889 is the
 *            bijective bit-reverse (reverse odd part's binary digits, keep
 *            trailing zeros) and A263273 is the bijective base-3 reverse
 * Range:     u8 n <= 158, u16 n <= 19684, u32 n <= 19684, u64 n <= 19684,
 *            u128 n <= 19684, big any n
 * Validated: full, pass, 19685 terms through n = 19684 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A265369_adj_rev(seq_t n, unsigned base)
{
    if (n == (seq_t)0) return (seq_t)0;
    seq_t x = n;
    seq_t p = (seq_t)1;
    while ((x % (seq_t)base) == (seq_t)0) {
        x /= (seq_t)base;
        p *= (seq_t)base;
    }
    seq_t rev = (seq_t)0;
    while (x > (seq_t)0) {
        rev = rev * (seq_t)base + (x % (seq_t)base);
        x /= (seq_t)base;
    }
    return rev * p;
}

seq_t a(idx_t n)
{
    seq_t x = (seq_t)n;
    x = A265369_adj_rev(x, 2);
    x = A265369_adj_rev(x, 3);
    x = A265369_adj_rev(x, 2);
    return x;
}
