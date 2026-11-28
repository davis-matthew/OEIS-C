/*
 * A056648  a(n) = A034444(A056647(n)).
 * https://oeis.org/A056648
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2^r, where r =
 *            A001221(A000188(A001405(n))/A055229(A001405(n))); r is the
 *            number of primes p whose exponent e in binomial(n, floor(n/2))
 *            is even and >= 2, or odd and >= 5. Exponents come from
 *            Legendre's formula
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 104 terms through n = 104 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    idx_t k = n / 2;
    idx_t r = n - k;
    unsigned count = 0;
    unsigned char *comp;
    idx_t p, q, m;
    seq_t result = 1;
    unsigned i;

    if (n < 2) return 1;

    comp = (unsigned char *)calloc((size_t)n + 1, 1);
    if (!comp) return 1;

    for (p = 2; p <= n; p++) {
        if (comp[p]) continue;
        if (p <= n / p) {
            for (m = p * p; m <= n; m += p) comp[m] = 1;
        }
        /* exponent of p in C(n,k) by Legendre */
        {
            idx_t e = 0;
            q = p;
            for (;;) {
                e += n / q - k / q - r / q;
                if (q > n / p) break;
                q *= p;
            }
            /* A000188 gives p^floor(e/2); A055229 removes one p when e is odd and >= 3 */
            if ((e >= 2 && e % 2 == 0) || (e >= 5 && e % 2 == 1)) count++;
        }
    }
    free(comp);

    for (i = 0; i < count; i++) result *= 2;
    return result;
}
