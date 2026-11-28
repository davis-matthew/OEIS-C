/*
 * A115818  Sequence A115817 in binary.
 * https://oeis.org/A115818
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A007088(A115817(n)); A115817(n) is found by a search for
 *            the n-th i >= 0 with (4*i AND 13*i) = 0 (equivalent to 4i XOR
 *            13i = 17i)
 * Range:     u8 n <= 1, u16 n <= 5, u32 n <= 28, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 28 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A115817_a(idx_t n)
{
    seq_t v = 0;
    idx_t count = 0;
    for (;; v++) {
        seq_t a4 = v * (seq_t)4;
        seq_t a13 = v * (seq_t)13;
        if ((a4 & a13) == (seq_t)0) {
            if (count == n)
                return v;
            count++;
        }
    }
}

static seq_t A007088_a(seq_t m)
{
    seq_t result = 0;
    seq_t p = 1;
    while (m > 0) {
        if ((m & 1) != 0)
            result += p;
        m >>= 1;
        p *= 10;
    }
    return result;
}

seq_t a(idx_t n)
{
    return A007088_a(A115817_a(n));
}
