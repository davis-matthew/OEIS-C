/*
 * A002586  Smallest prime factor of 2^n + 1.
 * https://oeis.org/A002586
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, nice
 * Formula:   a(n) = least prime p == 1 (mod 2^(v+2)) (v = 2-adic valuation of n,
 *            v >= 2) with 2^n == -1 (mod p); 3, 5, 17 for v = 0, 1, 2
 * Range:     u8 n <= 7, u16 n <= 15, u32 n <= 127, u64 n <= 127,
 *            u128 n <= 127, big n <= 127
 * Validated: full, timeout, 127 terms through n = 127 (2026-11-25)
 * Helpers:   mulmod
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mulmod.h"

static uint64_t spf_powmod2(uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m, b = 2 % m;
    while (e > 0) {
        if (e & 1) r = mulmod(r, b, m);
        b = mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

/* Smallest prime factor of 2^n + 1 (n >= 1).  Every prime p | 2^n+1 has
   ord_p(2) = 2^(k+1)*d with 2^k || n and d | n/2^k odd, so p == 1 (mod 2^(k+1));
   for k >= 2 also p == 1 (mod 8), 2 is a QR mod p and p == 1 (mod 2^(k+2)).
   The candidates of that form are scanned in increasing order with no bound:
   the first one with 2^n == -1 is prime (a composite one would have a smaller
   qualifying prime factor), so the answer is exact, and large factors (e.g.
   F7 = 2^128+1, smallest factor 59649589127497217) simply take long. */
static uint64_t spf_2n1(uint64_t n)
{
    uint64_t k = 0, m = n, step, p;
    if (n & 1) return 3;
    if ((n & 3) == 2) return 5;
    if ((n & 7) == 4) return 17;
    while ((m & 1) == 0) { m >>= 1; k++; }
    step = (uint64_t)1 << (k + 2);
    for (p = step + 1;; p += step) {
        if (p % 3 == 0 || p % 5 == 0 || p % 7 == 0) continue;
        if (spf_powmod2(n, p) == p - 1) return p;
    }
}

seq_t a(idx_t n)
{
    return (seq_t)spf_2n1((uint64_t)n);
}
