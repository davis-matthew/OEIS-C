/*
 * A359509  a(n) is the number of subsets {b_1, b_2, ..., b_t} of {n, n+1,
 *          ..., A359506(n)} containing n with the property that b_1 XOR b_2
 *          XOR ... XOR b_t = 0.
 * https://oeis.org/A359509
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2^A000295(A359508(n)) for n > 0, a(0) = 1, where
 *            A000295(m) = 2^m - m - 1 and A359508(1)=0,
 *            A359508(2)=A359508(3)=1, A359508(4k)=1, A359508(4k+1)=2,
 *            A359508(4k+2)=1, A359508(4k+3)=A359508(k)+2 (conjectured)
 * Range:     u8 n <= 22, u16 n <= 46, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 74 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A359508_k(idx_t n)
{
    uint64_t add = 0;
    uint64_t base;
    while (n >= 4 && (n & 3) == 3) {
        add += 2;
        n >>= 2;
    }
    if (n == 1) base = 0;
    else if (n == 2 || n == 3) base = 1;
    else {
        switch ((int)(n & 3)) {
            case 0: base = 1; break;
            case 1: base = 2; break;
            default: base = 1; break;
        }
    }
    return add + base;
}

static uint64_t A000295_e(uint64_t m)
{
    /* 2^m - m - 1 via recurrence r = 2r + i - 1 */
    uint64_t r = 0, i;
    for (i = 1; i <= m; i++) {
        r = r * 2 + (i - 1);
    }
    return r;
}

seq_t a(idx_t n)
{
    seq_t r = 1;
    uint64_t e, i;
    if (n == 0) return r;
    e = A000295_e(A359508_k(n));
    for (i = 0; i < e; i++) {
        r = r * 2;
    }
    return r;
}
