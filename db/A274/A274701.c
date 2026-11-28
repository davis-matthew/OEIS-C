/*
 * A274701  First differences of A259280.
 * https://oeis.org/A274701
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = ceiling(k) if n is in A185869 else floor(k), where k =
 *            (A002024(n)+1)/2; A185869 membership: n = m(2m-1) + d with d
 *            odd, 1 <= d <= 2m-1 (binary search on m)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 A274701_u128;

static A274701_u128 A274701_hex(A274701_u128 m)
{
    return m * (2 * m - 1);
}

static int A274701_in_A185869(idx_t n)
{
    A274701_u128 N = (A274701_u128)n;
    A274701_u128 lo = 0, hi = 4294967296ULL;
    while (lo < hi) {
        A274701_u128 mid = (lo + hi + 1) / 2;
        if (A274701_hex(mid) < N) lo = mid;
        else hi = mid - 1;
    }
    A274701_u128 m = lo;
    A274701_u128 d = N - A274701_hex(m);   /* m = 0 gives hex 0 */
    return (d < 2 * m) && (d & 1);
}

seq_t a(idx_t n)
{
    A274701_u128 N = (A274701_u128)n;
    A274701_u128 target = 2 * N;
    A274701_u128 lo = 1, hi = 1;
    while (hi * (hi + 1) < target) hi *= 2;
    lo = hi / 2;
    if (lo < 1) lo = 1;
    while (lo < hi) {
        A274701_u128 mid = lo + (hi - lo) / 2;
        if (mid * (mid + 1) < target) lo = mid + 1;
        else hi = mid;
    }
    A274701_u128 k = lo;                   /* A002024(n) */
    A274701_u128 r = A274701_in_A185869(n) ? (k + 2) / 2 : (k + 1) / 2;
    return (seq_t)r;
}
