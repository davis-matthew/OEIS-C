/*
 * A144182  Eigentriangle, row sums = A144181.
 * https://oeis.org/A144182
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = A118434(n-k)*s(k), s(0)=1, s(k)=A144181(k-1) for k>=1,
 *            A144181: b(n)=b(n-1)+2*b(n-3), b(0)=1,b(1)=1,b(2)=3,b(3)=9;
 *            A118434: a(4j)=(-4)^j, a(4j+1)=0, a(4j+2)=2*(-4)^j,
 *            a(4j+3)=-(-4)^(j-1)... as 4^j*(-1)^(j-1); triangle read by rows
 * Range:     i8 n <= 61, i16 n <= 65, i32 n <= 65, i64 n <= 65, i128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <math.h>
#include <stdint.h>

static seq_t A144181_a(idx_t n)
{
    if (n == 0u) return (seq_t)1;
    if (n == 1u) return (seq_t)1;
    if (n == 2u) return (seq_t)3;
    if (n == 3u) return (seq_t)9;
    seq_t m0 = (seq_t)1, m1 = (seq_t)3, m2 = (seq_t)9;
    for (idx_t i = 4; i <= n; ++i) {
        seq_t next = m2 + (seq_t)2 * m0;
        m0 = m1;
        m1 = m2;
        m2 = next;
    }
    return m2;
}

static seq_t pow4_local(idx_t k)
{
    seq_t p = (seq_t)1;
    for (idx_t i = 0; i < k; ++i) p = p * (seq_t)4;
    return p;
}

static seq_t A118434_a(idx_t m)
{
    idx_t k;
    seq_t v;
    switch (m & 3u) {
    case 0:
        k = m >> 2;
        v = pow4_local(k);
        if (k & 1u) v = -v;
        return v;
    case 1:
        return (seq_t)0;
    case 2:
        k = (m - 2) >> 2;
        v = pow4_local(k) * (seq_t)2;
        if (k & 1u) v = -v;
        return v;
    default:
        k = (m + 1) >> 2;
        v = pow4_local(k);
        if ((k & 1u) == 0) v = -v;
        return v;
    }
}

seq_t a(idx_t n)
{
    idx_t r = (idx_t)((sqrt(8.0 * (double)n + 1.0) - 1.0) / 2.0);
    while (r > 0 && (unsigned __int128)r * (r + 1) / 2 > n) --r;
    while ((unsigned __int128)(r + 1) * (r + 2) / 2 <= n) ++r;
    idx_t k = n - (idx_t)((unsigned __int128)r * (r + 1) / 2);
    seq_t s = (k == 0) ? (seq_t)1 : A144181_a(k - 1);
    return A118434_a(r - k) * s;
}
