/*
 * A083926  Inverse function of N -> N injection A072795.
 * https://oeis.org/A083926
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = j if A072795(j) = n, else 0, where A072795(j) = j + C_k
 *            for the unique k with sum_{i<k} C_i <= j < sum_{i<=k} C_i (C_k =
 *            Catalan numbers). The code searches k with C_k <= n and checks
 *            whether j = n - C_k lies in block k
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t m = (seq_t)n;
    seq_t cum = 0;
    seq_t cat = 1;
    idx_t k = 0;

    while (cat <= m) {
        seq_t j = m - cat;
        if (j >= cum && (j - cum) < cat) {
            return j;
        }
        /* advance: C_{k+1} = C_k*(4k+2)/(k+2), guarded against overflow */
        seq_t mul = (seq_t)(4 * k + 2);
        seq_t div = (seq_t)(k + 2);
        seq_t q = cat / div;
        seq_t r = cat % div;
        if (q > m / mul) break;
        seq_t t = (r * mul) / div;
        seq_t base = q * mul;
        if (t > m - base) break;
        cum += cat;
        cat = base + t;
        ++k;
    }
    return 0;
}
