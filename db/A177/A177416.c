/*
 * A177416  Triangle read by rows: T(n,k) = 2^A141468(n) mod prime(k).
 * https://oeis.org/A177416
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(n,k) = 2^A141468(n) mod prime(k), 1<=k<=n, read by rows;
 *            A141468(1)=0, A141468(n)=(n-1)-th nonprime number for n>1
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool T177416_isp(uint64_t x)
{
    if (x < 2) return false;
    for (uint64_t d = 2; d * d <= x; d++)
        if (x % d == 0) return false;
    return true;
}

static uint64_t T177416_pm(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = r * b % m;
        b = b * b % m;
        e >>= 1;
    }
    return r;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t r = 1;
    while ((r * (r + 1)) / 2 < n) r++;
    idx_t k = n - (r * (r - 1)) / 2;

    uint64_t e = 0;
    if (r > 1) {
        idx_t cnt = 0;
        uint64_t c = 0;
        while (cnt < r - 1) {
            c++;
            if (!T177416_isp(c)) cnt++;
        }
        e = c;
    }

    uint64_t p = 1;
    idx_t j = 0;
    while (j < k) {
        p++;
        if (T177416_isp(p)) j++;
    }
    return (seq_t)T177416_pm(2, e, p);
}
