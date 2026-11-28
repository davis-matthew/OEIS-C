/*
 * A329071  a(n) = phi(A275314(n)) - mu(A275314(n)), where A275314(n) is
 *          Euler's gradus function.
 * https://oeis.org/A329071
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = phi(g) - mu(g), where g = A275314(n) = 1 + Sum_{p^k||n}
 *            k*(p-1)
 * Range:     u8 n <= 76, u16 n <= 76, u32 n <= 76, u64 n <= 76, u128 n <= 76,
 *            big any n
 * Validated: partial, pass, 76 terms through n = 76 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A329071_gradus(uint64_t n)
{
    uint64_t g = 1;
    uint64_t m = n;
    for (uint64_t p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) { m /= p; e++; }
            g += e * (p - 1);
        }
    }
    if (m > 1) g += m - 1;
    return g;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    uint64_t g = A329071_gradus((uint64_t)n);
    uint64_t m = g;
    uint64_t phi = 1;
    int sqfree = 1;
    int k = 0;
    for (uint64_t p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            m /= p;
            phi *= (p - 1);
            k++;
            while (m % p == 0) {
                m /= p;
                phi *= p;
                sqfree = 0;
            }
        }
    }
    if (m > 1) { phi *= (m - 1); k++; }
    seq_t r = (seq_t)phi;
    if (sqfree) {
        if (k & 1) r += 1;
        else r -= 1;
    }
    return r;
}
