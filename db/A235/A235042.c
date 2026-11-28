/*
 * A235042  Factorization-preserving bijection from GF(2)[X]-polynomials to
 *          nonnegative integers, version which fixes the elements that are
 *          irreducible in both semirings.
 * https://oeis.org/A235042
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = product of images of the GF(2)[X]-irreducible factors of
 *            n (multiplicative); a(p)=p if p is prime, else
 *            a(q)=A091209(A235044(q)); computed by factoring n over GF(2) and
 *            a search
 * Range:     u8 n <= 64, u16 n <= 2209, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8193 terms through n = 8192 (2026-11-26)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime.h"

static int A235042_deg(uint64_t x)
{
    int d = -1;
    while (x) { d++; x >>= 1; }
    return d;
}

static uint64_t A235042_pmod(uint64_t a, uint64_t b)
{
    int db = A235042_deg(b);
    int da;
    while (a && (da = A235042_deg(a)) >= db) a ^= b << (da - db);
    return a;
}

static uint64_t A235042_pgcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t r = A235042_pmod(a, b); a = b; b = r; }
    return a;
}

static uint64_t A235042_pmulmod(uint64_t a, uint64_t b, uint64_t m)
{
    int dm = A235042_deg(m);
    uint64_t r = 0;
    for (int i = A235042_deg(b); i >= 0; --i) {
        r <<= 1;
        if ((r >> dm) & 1) r ^= m;
        if ((b >> i) & 1) r ^= a;
    }
    return r;
}

static bool A235042_irr(uint64_t m)
{
    int d = A235042_deg(m);
    if (d < 1) return false;
    if (d == 1) return true;
    uint64_t g = 2;
    for (int i = 0; i < d / 2; ++i) {
        g = A235042_pmulmod(g, g, m);
        if (A235042_pgcd(m, g ^ 2) != 1) return false;
    }
    return true;
}

/* image of an irreducible polynomial f (as integer) */
static seq_t A235042_image(uint64_t f)
{
    if (is_prime((idx_t)f)) return (seq_t)f;
    uint64_t k = 0;
    for (uint64_t m = 4; m <= f; ++m)
        if (!is_prime((idx_t)m) && A235042_irr(m)) k++;
    uint64_t m = 1;
    while (k > 0) {
        ++m;
        if (is_prime((idx_t)m) && !A235042_irr(m)) k--;
    }
    return (seq_t)m;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    uint64_t r = (uint64_t)n;
    seq_t res = 1;
    for (uint64_t d = 2; 2 * A235042_deg(d) <= A235042_deg(r); ++d) {
        while (A235042_deg(r) >= A235042_deg(d) && A235042_pmod(r, d) == 0) {
            /* divide r by d */
            uint64_t q = 0, t = r;
            int dd = A235042_deg(d);
            int dt;
            while (t && (dt = A235042_deg(t)) >= dd) {
                t ^= d << (dt - dd);
                q |= (uint64_t)1 << (dt - dd);
            }
            r = q;
            res *= A235042_image(d);
        }
    }
    if (r > 1) res *= A235042_image(r);
    return res;
}
