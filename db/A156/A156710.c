/*
 * A156710  Triangle read by rows, A123191 * (A002605 * (A002605 * 0^(n-k))).
 * https://oeis.org/A156710
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,0)=1; T(n,k)=3*A002605(k) for 1<=k<n; T(n,n)=A002605(n) for
 *            n>=1, T(0,0)=1. A002605: b(m)=2*(b(m-1)+b(m-2)), b(0)=0, b(1)=1.
 *            Triangle read by rows
 * Range:     u8 n <= 33, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A002605_a(idx_t n)
{
    if (n == 0) return 0;
    if (n == 1) return 1;
    seq_t p2 = 0, p1 = 1, cur = 1;
    for (idx_t i = 2; i <= n; i++) {
        cur = 2 * (p1 + p2);
        p2 = p1;
        p1 = cur;
    }
    return cur;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    idx_t start = 0; /* index of first term in row r */
    while (start + r + 1 <= n) {
        start += r + 1;
        r++;
    }
    idx_t c = n - start;
    if (c == r) {
        if (r == 0) return (seq_t)1;
        return A002605_a(r);
    }
    if (c == 0) return (seq_t)1;
    return (seq_t)3 * A002605_a(c);
}
