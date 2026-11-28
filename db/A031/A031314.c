/*
 * A031314  Position of n-th 1 in A031312.
 * https://oeis.org/A031314
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of n-th 1 in the digit string of odd numbers
 *            1,3,5,...; computed by binary search on K (smallest K such that
 *            the first K odd numbers contain n ones, via digit-counting),
 *            then locating the 1 inside the K-th odd number 2K-1
 * Range:     u8 n <= 51, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned long long A031314_u64;

/* number of digit 1s in all integers 1..N */
static A031314_u64 A031314_c1(A031314_u64 N)
{
    A031314_u64 total = 0;
    for (A031314_u64 p = 1; p <= N; p *= 10) {
        A031314_u64 high = N / (p * 10);
        A031314_u64 cur = (N / p) % 10;
        A031314_u64 low = N % p;
        total += high * p;
        if (cur > 1) total += p;
        else if (cur == 1) total += low + 1;
        if (p > N / 10) break;
    }
    return total;
}

static A031314_u64 A031314_ones_of(A031314_u64 x)
{
    A031314_u64 c = 0;
    while (x) { if (x % 10 == 1) c++; x /= 10; }
    return c;
}

/* number of 1 digits among the first K odd numbers */
static A031314_u64 A031314_F(A031314_u64 K)
{
    A031314_u64 Q = K / 5, r = K % 5;
    A031314_u64 res = 0;
    if (Q > 0) res += 5 * A031314_c1(Q - 1);
    res += r * A031314_ones_of(Q);
    res += Q + (r > 0 ? 1 : 0);
    return res;
}

seq_t a(idx_t n)
{
    A031314_u64 nn = (A031314_u64)n;
    A031314_u64 lo = 1, hi = 5 * nn + 5;
    while (lo < hi) {
        A031314_u64 mid = lo + (hi - lo) / 2;
        if (A031314_F(mid) >= nn) hi = mid;
        else lo = mid + 1;
    }
    A031314_u64 K = lo;
    A031314_u64 t = nn - A031314_F(K - 1); /* t-th one inside the number, t >= 1 */
    A031314_u64 v = 2 * K - 1;

    /* digits of v, most significant first */
    unsigned char dg[24];
    int len = 0;
    {
        unsigned char tmp[24];
        A031314_u64 x = v;
        while (x) { tmp[len++] = (unsigned char)(x % 10); x /= 10; }
        for (int i = 0; i < len; i++) dg[i] = tmp[len - 1 - i];
    }
    int p = 0;
    for (int i = 0; i < len; i++) {
        if (dg[i] == 1) {
            if (t == 1) { p = i; break; }
            t--;
        }
    }

    /* total digits of the first K-1 odd numbers */
    seq_t M = (seq_t)(K - 1);
    seq_t total = 0;
    seq_t p10 = 1; /* 10^(d-1) */
    seq_t d = 1;
    while (1) {
        seq_t cnt = (d == 1) ? (seq_t)5 : (seq_t)45 * (p10 / 10);
        if (M < cnt) { total += M * d; break; }
        total += cnt * d;
        M -= cnt;
        d++;
        p10 *= 10;
    }
    return total + (seq_t)p + 1;
}
