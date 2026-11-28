/*
 * A026256  a(n) = |s(n) - n|, where s = A026255.
 * https://oeis.org/A026256
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = |s(n) - n|, where s = A026255 is the involution swapping
 *            floor(k*sqrt(3)) and floor(k*(3+sqrt(3))/2). Computed by binary
 *            search on k
 * Range:     u8 n <= 12, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A026256_isqrt(seq_t x)
{
    seq_t hi = 1, lo, mid;
    while (hi * hi <= x) hi <<= 1;
    lo = hi >> 1;               /* lo*lo <= x < hi*hi */
    while (hi - lo > 1) {
        mid = lo + (hi - lo) / 2;
        if (mid * mid <= x) lo = mid; else hi = mid;
    }
    return lo;
}

static seq_t A026256_A(seq_t k)
{
    return A026256_isqrt((seq_t)3 * k * k);
}

static seq_t A026256_B(seq_t k)
{
    return ((seq_t)3 * k + A026256_A(k)) / 2;
}

seq_t a(idx_t n)
{
    seq_t target = (seq_t)n;
    seq_t s = 0, lo, hi, mid, v;
    int found = 0;

    lo = 1; hi = target;
    while (lo <= hi) {
        mid = lo + (hi - lo) / 2;
        v = A026256_A(mid);
        if (v == target) { s = A026256_B(mid); found = 1; break; }
        if (v < target) lo = mid + 1;
        else hi = mid - 1;
    }
    if (!found) {
        lo = 1; hi = target;
        while (lo <= hi) {
            mid = lo + (hi - lo) / 2;
            v = A026256_B(mid);
            if (v == target) { s = A026256_A(mid); found = 1; break; }
            if (v < target) lo = mid + 1;
            else hi = mid - 1;
        }
    }
    if (!found) return 0;
    return s > target ? s - target : target - s;
}
