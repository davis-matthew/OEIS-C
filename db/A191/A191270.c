/*
 * A191270  Positions of 1 in A191269.
 * https://oeis.org/A191270
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A191269, the fixed point of
 *            0->001, 1->02, 2->01 (found by scanning)
 * Range:     u8 n <= 70, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static int A191269_a(idx_t n) {
    idx_t l0[64], l1[64], l2[64];
    idx_t depth = 0;
    l0[0] = l1[0] = l2[0] = (idx_t)1;
    while (l0[depth] < n) {
        ++depth;
        l0[depth] = 2 * l0[depth - 1] + l1[depth - 1];
        l1[depth] = l0[depth - 1] + l2[depth - 1];
        l2[depth] = l0[depth - 1] + l1[depth - 1];
    }
    idx_t pos = n;
    int letter = 0;
    for (idx_t d = depth; d > 0; --d) {
        idx_t len0 = l0[d - 1];
        if (letter == 0) {
            if (pos <= len0) {
                letter = 0;
            } else if (pos <= len0 + len0) {
                pos -= len0;
                letter = 0;
            } else {
                pos -= 2 * len0;
                letter = 1;
            }
        } else if (letter == 1) {
            if (pos <= len0) {
                letter = 0;
            } else {
                pos -= len0;
                letter = 2;
            }
        } else {
            if (pos <= len0) {
                letter = 0;
            } else {
                pos -= len0;
                letter = 1;
            }
        }
    }
    return letter;
}

seq_t a(idx_t n) {
    idx_t count = 0;
    idx_t m = 0;
    while (count < n) {
        ++m;
        if (A191269_a(m) == 1) ++count;
    }
    return (seq_t)m;
}
