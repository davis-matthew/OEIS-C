/*
 * A226166  One half of the length of the period of the principal indefinite
 *          quadratic binary form of discriminant D(n) = A079896(n).
 * https://oeis.org/A226166
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/2) * length of the rho-cycle of reduced indefinite
 *            forms containing the principal form [1,b(D),c(D)], D =
 *            A079896(n); computed by iterating the reduction operator until
 *            the cycle closes
 * Range:     u8 n <= 112, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    /* find D = n-th non-square integer congruent to 0 or 1 mod 4 */
    idx_t found = 0;
    seq_t D = 1;
    seq_t s = 1; /* floor(sqrt(D)) */
    while (1) {
        ++D;
        while ((s + 1) * (s + 1) <= D) ++s;
        seq_t m4 = D % 4;
        if ((m4 == 0 || m4 == 1) && s * s != D) {
            ++found;
            if (found == n) break;
        }
    }

    seq_t f = s + 1; /* ceil(sqrt(D)) */
    seq_t b0;
    if ((f % 2) == (D % 2)) b0 = f - 2; else b0 = f - 1;
    seq_t C0 = (D - b0 * b0) / 4;

    seq_t A = 1, b = b0, C = C0;
    idx_t steps = 0;
    while (1) {
        /* rho step: new |a| = C, b' = s - ((s+b) mod 2C), new |c| = (D-b'^2)/(4C) */
        seq_t m = 2 * C;
        seq_t nb = s - ((s + b) % m);
        seq_t nC = (D - nb * nb) / (4 * C);
        A = C;
        b = nb;
        C = nC;
        ++steps;
        if ((steps % 2) == 0 && A == 1 && b == b0 && C == C0) break;
    }
    return (seq_t)(steps / 2);
}
