/*
 * A123916  Number of binary words whose (unique) decreasing Lyndon
 *          decomposition is into Lyndon words each with an odd number of 1's;
 *          EULER transform of A000048.
 * https://oeis.org/A123916
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   A(x)^2 = A(x^2)/(1-2x). With A(x) = x*B(x) and C(x) = B(x)^2 =
 *            B(x^2)/(1-2x): C(0) = 1, C(m) = 2*C(m-1) + [m even]*B(m/2); B(0)
 *            = 1, B(m) = C(m-1) - Sum_{i=1..floor((m-1)/2)} B(i)*B(m-i) - [m
 *            even]*binomial(B(m/2),2); a(n) = B(n-1). (Written so that
 *            nothing is divided after it could have wrapped,...
 * Range:     u8 n <= 11, u16 n <= 19, u32 n <= 36, u64 n <= 68, u128 n <= 133,
 *            big any n
 * Validated: full, pass, 700 terms through n = 700 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    size_t M = (size_t)(n - 1);
    seq_t *B = mem_new(seq_t, M + 1);
    B[0] = 1;
    seq_t Cprev = 1; /* C[m-1] */
    for (size_t m = 1; m <= M; m++) {
        seq_t b = Cprev;
        size_t half = (m - 1) / 2;
        for (size_t i = 1; i <= half; i++) b -= B[i] * B[m - i];
        seq_t Cm = Cprev * 2;
        if ((m & 1) == 0) {
            seq_t k = B[m / 2];
            seq_t km1 = k - 1;
            seq_t t;
            if ((k & 1) == 0) t = (k / 2) * km1;
            else t = k * (km1 / 2);
            b -= t;
            Cm += k;
        }
        B[m] = b;
        Cprev = Cm;
    }
    seq_t res = B[M];
    mem_free(B);
    return res;
}
