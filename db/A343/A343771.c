/*
 * A343771  Smallest k such that circle centered at the origin and with radius
 *          sqrt(k) passes through exactly 6*n integer points in the hexagonal
 *          lattice (see A004016).
 * https://oeis.org/A343771
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   r(k) = 6 prod_{p = 1 mod 3} (e_p + 1) when every p = 2 mod 3
 *            has even exponent, so the least k with r(k) = 6n is prod q_i^(f_i
 *            - 1) over the multiplicative partition n = f_1 f_2 ... (f_1 >= f_2
 *            >= ...) that makes it least, q_i the i-th prime = 1 mod 3; the
 *            partition is chosen by comparing logarithms and the product
 *            formed in seq_t
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 12, u64 n <= 28, u128 n <= 46,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>
#include <stddef.h>

/* The old code used the prime factorisation of n (all f_i prime); the least
   k can need composite f_i: 128 = 4*2*2*2*2*2 gives 7^3*13*19*31*37*43 =
   4178524441 < 7*13*19*31*37*43*61. */
static const uint64_t A343771_q[] = {
    7, 13, 19, 31, 37, 43, 61, 67, 73, 79, 97, 103, 109, 127, 139, 151, 157,
    163, 181, 193, 199, 211, 223, 229, 241, 271, 277, 283, 307, 313, 331,
    337, 349, 367, 373, 379, 397, 409, 421, 433, 439, 457, 463, 487, 499,
    523, 541, 547, 571, 577, 601, 607, 613, 619, 631, 643, 661, 673, 691
};
#define A343771_NQ (sizeof A343771_q / sizeof A343771_q[0])

/* least log of prod q_{i+j}^(f_j - 1) over partitions of m into factors
   <= maxf, nonincreasing; the factors chosen go into f[] (0-terminated) */
static long double A343771_best(uint64_t m, size_t i, uint64_t maxf, uint64_t *f)
{
    long double best = -1.0L;
    uint64_t g, sub[64];
    if (m == 1) { f[0] = 0; return 0.0L; }
    if (i >= A343771_NQ) return -1.0L;
    for (g = (m < maxf ? m : maxf); g >= 2; g--) {
        long double v, r;
        if (m % g) continue;
        r = A343771_best(m / g, i + 1, g, sub);
        if (r < 0) continue;
        v = (long double)(g - 1) * logl((long double)A343771_q[i]) + r;
        if (best < 0 || v < best) {
            size_t k = 0;
            best = v;
            f[0] = g;
            do { f[k + 1] = sub[k]; } while (sub[k++] != 0);
        }
    }
    return best;
}

seq_t a(idx_t n)
{
    uint64_t f[66];
    seq_t r = 1;
    size_t i;
    uint64_t e;
    if (n <= 1) return (seq_t)1;
    if (A343771_best((uint64_t)n, 0, (uint64_t)n, f) < 0) return (seq_t)0;
    for (i = 0; f[i] != 0; i++)
        for (e = 1; e < f[i]; e++) r *= (seq_t)A343771_q[i];
    return r;
}
