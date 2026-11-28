/*
 * A324497  Denominator of fractional part of average number of bit toggles to
 *          reach n as defined in A324495. The numerator is given in A324496.
 * https://oeis.org/A324497
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = denominator of frac(T), where T = sum_{i=1..w} D(i), w =
 *            popcount(n), L = bit length of n, D(L) = 1, D(i-1) = (L +
 *            (L-i+1)*D(i))/(i-1) (A324495/A324496)
 * Range:     u8 n <= 31, u16 n <= 518, u32 n <= 4096, u64 n <= 4096,
 *            u128 n <= 4096, big any n
 * Validated: full, pass, 4096 terms through n = 4096 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A324497_gcd(seq_t x, seq_t y)
{
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    int L = 0;
    int k = 0;
    idx_t t = n;
    while (t != 0) {
        ++L;
        if (t & 1) ++k;
        t >>= 1;
    }
    if (L == 0) L = 1;

    seq_t numD = 1, denD = 1;
    seq_t sum_num = 0, sum_den = 1;

    for (int i = L; i >= 1; --i) {
        if (i <= k) {
            seq_t nn = sum_num * denD + numD * sum_den;
            seq_t nd = sum_den * denD;
            seq_t g = A324497_gcd(nn, nd);
            if (g > 1) {
                nn /= g;
                nd /= g;
            }
            sum_num = nn;
            sum_den = nd;
        }
        if (i == 1) break;

        int next = i - 1;
        seq_t tn = (seq_t)L * denD + (seq_t)(L - next) * numD;
        seq_t td = denD * (seq_t)next;
        seq_t g = A324497_gcd(tn, td);
        if (g > 1) {
            tn /= g;
            td /= g;
        }
        numD = tn;
        denD = td;
    }

    /* reduced denominator of the fractional part */
    return sum_den;
}
