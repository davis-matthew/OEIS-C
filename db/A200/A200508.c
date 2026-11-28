/*
 * A200508  Least m>0 such that n = 8^x-y^2 (mod m) has no solution, or 0 if
 *          no such m exists.
 * https://oeis.org/A200508
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least m with n != 8^x - y^2 (mod m) for all x, y; 0 when
 *            n = 8^x - y^2 in integers (A051219)
 * Range:     u8 n <= 230, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

/* does n == 8^x - y^2 (mod m) have a solution? */
static bool solvable(uint64_t n, uint64_t m)
{
    bool *qr = (bool *)calloc(m, sizeof(bool)), *seen = (bool *)calloc(m, sizeof(bool)), ok = false;
    for (uint64_t y = 0; y < m; y++) qr[y * y % m] = true;
    for (uint64_t p = 1 % m; !seen[p]; p = p * 8 % m) {
        seen[p] = true;
        if (qr[(p + m - n % m) % m]) { ok = true; break; }
    }
    free(qr); free(seen);
    return ok;
}

static bool is_sq(unsigned __int128 v)
{
    unsigned __int128 r = 0, b = (unsigned __int128)1 << 63;   /* bitwise isqrt, v < 2^126 */
    for (; b; b >>= 1) if ((r + b) * (r + b) <= v) r += b;
    return r * r == v;
}

/* As in the entry's PARI program: test moduli m = 1, 2, ... and, interleaved,
   exponents x with x^3 < m for an integer solution 8^x - y^2 = n (exact for
   x <= 42, 8^x < 2^127).  A modulus without solutions proves n is not of
   the form; an integer solution gives a(n) = 0.  Neither search is capped. */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, x = 0;
    for (uint64_t m = 1;; m++) {
        for (; x * x * x < m && x <= 42; x++) {
            unsigned __int128 p = (unsigned __int128)1 << (3 * x);
            if (p >= N && is_sq(p - N)) return 0;
        }
        if (!solvable(N, m)) return (seq_t)m;
    }
}
