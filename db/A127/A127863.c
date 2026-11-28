/*
 * A127863  Coefficients of modular form for elliptic curve "243b1": y^2 + y =
 *          x^3 + 2 divided by q in powers of q^3.
 * https://oeis.org/A127863
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = b(3n+1), b multiplicative: b(3^e) = 0^e; b(p^e) = (1 +
 *            (-1)^e)/2 (-p)^(e/2) for p = 2 (mod 3); b(p^e) = b(p) b(p^(e-1)) -
 *            p b(p^(e-2)) for p = 1 (mod 3), b(p) = -sum_{x=0..p-1} Kronecker(4x^3
 *            + 9, p) (Somos)
 * Range:     i8 n <= 309, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The old code's b(p) for p = 1 (mod 3) was wrong (a(114) = b(343) = b(7^3)
   = 55). b(p) is the Legendre-symbol sum, O(p). */
static int A127863_leg(uint64_t a, uint64_t p)
{
    uint64_t r = 1, e;
    a %= p;
    if (a == 0) return 0;
    for (e = (p - 1) / 2; e; e >>= 1) {
        if (e & 1) r = (uint64_t)((unsigned __int128)r * a % p);
        a = (uint64_t)((unsigned __int128)a * a % p);
    }
    return r == 1 ? 1 : -1;
}

static seq_t A127863_bpp(uint64_t p, uint64_t e)
{
    if (p == 3) return (seq_t)(e == 0 ? 1 : 0);
    if (p % 3 == 2) {
        seq_t r = 1;
        uint64_t i;
        if (e % 2) return (seq_t)0;
        for (i = 0; i < e / 2; i++) r *= (seq_t)0 - (seq_t)p;
        return r;
    } else {
        int64_t s = 0;
        uint64_t x, i;
        seq_t b0 = 1, b1, b2;
        for (x = 0; x < p; x++)
            s += A127863_leg((4 * (uint64_t)((unsigned __int128)x * x % p * x % p) + 9) % p, p);
        b1 = (seq_t)(-s);
        if (e == 0) return b0;
        for (i = 2; i <= e; i++) {                /* b(p^i) = b(p) b(p^(i-1)) - p b(p^(i-2)) */
            b2 = (seq_t)(-s) * b1 - (seq_t)p * b0;
            b0 = b1; b1 = b2;
        }
        return b1;
    }
}

seq_t a(idx_t n)
{
    uint64_t m = 3 * (uint64_t)n + 1, p;
    seq_t r = 1;
    for (p = 2; p * p <= m; p++) {
        uint64_t e = 0;
        while (m % p == 0) { m /= p; e++; }
        if (e) r *= A127863_bpp(p, e);
    }
    if (m > 1) r *= A127863_bpp(m, 1);
    return r;
}
