/*
 * A024368  a(n) = s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n+1-k), where k = [
 *          (n+1)/2 ], s = A023532, t = (Lucas numbers).
 * https://oeis.org/A024368
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} s(i)*L(n+1-i), k = floor((n+1)/2), s =
 *            A023532 (0 if i = m*(m+3)/2, else 1), L = Lucas numbers (L(0)=2,
 *            L(1)=1, L(m)=L(m-1)+L(m-2))
 * Range:     u8 n <= 10, u16 n <= 21, u32 n <= 32, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 32 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t k = (n + 1) / 2;
    seq_t cur = 2, next = 1;   /* L(0), L(1) */
    idx_t j;
    for (j = 0; j < n; j++) {
        seq_t t = cur + next;
        cur = next;
        next = t;
    }
    /* now cur = L(n), next = L(n+1) */
    seq_t sum = 0;
    idx_t m = 1;
    idx_t z = 2;               /* next index of form m*(m+3)/2 with m>=1 */
    idx_t i;
    for (i = 1; i <= k; i++) {
        if (i == z) {
            m++;
            z += m + 1;        /* z_{m} = z_{m-1} + m + 1 */
        } else {
            sum += cur;
        }
        seq_t prev = next - cur;
        next = cur;
        cur = prev;
    }
    return sum;
}
