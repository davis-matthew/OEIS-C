/*
 * A360940  Numbers k such that k / A000005(k) + k / A000010(k) is an integer.
 * https://oeis.org/A360940
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that k/A000005(k) + k/A000010(k) is an
 *            integer, i.e. A000005(k)*A000010(k) divides
 *            k*(A000005(k)+A000010(k)); found by a linear search over k
 * Range:     u8 n <= 20, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static void A360940_dphi(uint64_t k, uint64_t *d, uint64_t *phi)
{
    uint64_t m = k, p;
    uint64_t dd = 1, ph = 1;
    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            unsigned e = 0;
            m /= p;
            e = 1;
            ph *= (p - 1);
            while (m % p == 0) {
                m /= p;
                e++;
                ph *= p;
            }
            dd *= (e + 1);
        }
    }
    if (m > 1) {
        dd *= 2;
        ph *= (m - 1);
    }
    *d = dd;
    *phi = ph;
}

seq_t a(idx_t n)
{
    static uint64_t *terms = NULL;
    static size_t cnt = 0, cap = 0;
    static uint64_t next_k = 1;

    if (n < 1) return (seq_t)0;

    while (cnt < (size_t)n) {
        uint64_t k = next_k++;
        uint64_t d, ph;
        A360940_dphi(k, &d, &ph);
        if ((k * (d + ph)) % (d * ph) == 0) {
            if (cnt == cap) {
                size_t nc = cap ? cap * 2 : 64;
                uint64_t *t = (uint64_t *)realloc(terms, nc * sizeof(uint64_t));
                if (!t) abort();
                terms = t;
                cap = nc;
            }
            terms[cnt++] = k;
        }
    }
    return (seq_t)terms[(size_t)n - 1];
}
