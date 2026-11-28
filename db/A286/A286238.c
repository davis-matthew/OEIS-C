/*
 * A286238  Triangle A286239 reversed.
 * https://oeis.org/A286238
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A286239(n, n+1-k) read by rows; A286239(r,c) = 0 if c
 *            does not divide r, else P(phi(r/c), c), P = Cantor pairing
 *            (2+(x+y)^2-x-3y)/2
 * Range:     u8 n <= 136, u16 n <= 10585, u32 n <= 10585, u64 n <= 10585,
 *            u128 n <= 10585, big any n
 * Validated: full, pass, 10585 terms through n = 10585 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

static seq_t
A286238_phi(idx_t m)
{
    if (m <= 1) return (seq_t)m;
    seq_t result = (seq_t)m;
    idx_t temp = m;
    for (idx_t p = 2; (uint64_t)p * p <= temp; ++p) {
        if (temp % p == 0) {
            while (temp % p == 0) temp /= p;
            result = result / (seq_t)p * (seq_t)(p - 1);
        }
    }
    if (temp > 1)
        result = result / (seq_t)temp * (seq_t)(temp - 1);
    return result;
}

static seq_t
A286238_pair(seq_t x, seq_t y)
{
    seq_t sum = x + y;
    seq_t sq  = sum * sum;
    seq_t num = (seq_t)2 + sq - x - (seq_t)3 * y;
    return num / (seq_t)2;
}

seq_t
a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    unsigned __int128 val = (unsigned __int128)8 * n + 1;
    long double d = sqrtl((long double)val);
    idx_t r = (idx_t)((d - 1.0L) / 2.0L);
    while ((unsigned __int128)r * (r + 1) / 2 < n) ++r;
    while (r > 0 && (unsigned __int128)(r - 1) * r / 2 >= n) --r;

    idx_t base = (idx_t)((unsigned __int128)r * (r - 1) / 2);
    idx_t k = n - base;
    idx_t c = r + 1 - k;   /* reversed column */

    if (c == 0 || r % c != 0) return (seq_t)0;
    idx_t m = r / c;
    return A286238_pair(A286238_phi(m), (seq_t)c);
}
