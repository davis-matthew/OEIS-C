/*
 * A242017  Smallest prime factor of composites in the sequence A000051(n) =
 *          2^n+1.
 * https://oeis.org/A242017
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A002586(k) for the n-th k >= 3 with 2^k+1 composite
 *            (k not in {4, 8, 16}: no Fermat prime beyond F4 is known, and F5..F32
 *            are proven composite; k = 2^j with j > 32 is far outside any range)
 * Range:     u8 n <= 26, u16 n <= 58, u32 n <= 122, u64 n <= 122,
 *            u128 n <= 122, big n <= 122
 * Validated: full, timeout, 122 terms through n = 122 (2026-11-25)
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
    /* k runs over 3, 5, 6, 7, 9, ...: n-th exponent >= 3 other than 4, 8, 16 */
    uint64_t k = (uint64_t)n + 2;
    if (k >= 4) k++;
    if (k >= 8) k++;
    if (k >= 16) k++;
    return (seq_t)spf_2n1(k);
}
