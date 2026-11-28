/*
 * A293442  Multiplicative with a(p^e) = A019565(e).
 * https://oeis.org/A293442
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, mult
 * Formula:   a(n) = Product_{p^e || n} A019565(e), where A019565(e) = Product
 *            of prime(k+1) over set bits k of e; multiplicative
 * Range:     u8 n <= 17279, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const uint32_t A293442_pr[16] = {2, 3, 5, 7, 11, 13, 17, 19,
                                        23, 29, 31, 37, 41, 43, 47, 53};

static seq_t A293442_sq(unsigned e)
{
    seq_t t = 1;
    unsigned k;
    for (k = 0; e != 0; ++k, e >>= 1)
        if (e & 1u) t *= (seq_t)A293442_pr[k];
    return t;
}

seq_t a(idx_t n)
{
    seq_t res = 1;
    uint64_t x = (uint64_t)n;
    uint64_t p;
    if (x <= 1) return 1;
    for (p = 2; p * p <= x; ++p) {
        if (x % p == 0) {
            unsigned e = 0;
            while (x % p == 0) { x /= p; ++e; }
            res *= A293442_sq(e);
        }
    }
    if (x > 1) res *= 2;
    return res;
}
