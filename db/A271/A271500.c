/*
 * A271500  Positions of terms greater than 1 in A271498.
 * https://oeis.org/A271500
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k such that A271498(k) > 1; found by a linear
 *            search, testing each k with the A271497 trajectory minimum
 *            (Brent cycle detection)
 * Range:     u8 n <= 46, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A271500_ones_len(unsigned len)
{
    seq_t r = 0;
    while (len--) r = (r << 1) | 1;
    return r;
}

static seq_t A271500_step(seq_t n)
{
    if ((n % 3) == 0) return n / 3;
    unsigned k = 0, L = 0;
    seq_t m = n;
    while (m > 0) {
        if ((m & 1) != 0) k++;
        m >>= 1;
        L++;
    }
    seq_t np = A271500_ones_len(k);
    seq_t npp = A271500_ones_len(L) - A271500_ones_len(L - k);
    return np + npp;
}

static seq_t A271500_trajmin(seq_t x)
{
    seq_t mn = x;
    seq_t tort = x;
    seq_t hare = A271500_step(x);
    if (hare < mn) mn = hare;
    unsigned long long power = 1, lam = 1;
    while (tort != hare) {
        if (power == lam) {
            tort = hare;
            power *= 2;
            lam = 0;
        }
        hare = A271500_step(hare);
        if (hare < mn) mn = hare;
        lam++;
    }
    return mn;
}

static unsigned long long A271500_cache_n = 0;
static unsigned long long A271500_cache_k = 0;

seq_t a(idx_t n)
{
    unsigned long long cnt = 0, k = 0;
    if (A271500_cache_n != 0 && A271500_cache_n <= (unsigned long long)n) {
        cnt = A271500_cache_n;
        k = A271500_cache_k;
    }
    while (cnt < (unsigned long long)n) {
        k++;
        if (A271500_trajmin((seq_t)k) > 1) cnt++;
    }
    A271500_cache_n = cnt;
    A271500_cache_k = k;
    return (seq_t)k;
}
