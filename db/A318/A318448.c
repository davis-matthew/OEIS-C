/*
 * A318448  a(n) = Sum_{d|n} A294898(d), where A294898(d) = A005187(d) -
 *          sigma(d).
 * https://oeis.org/A318448
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{d|n} (A005187(d) - sigma(d)) = 2*sigma(n) -
 *            Sum_{d|n} popcount(d) - Sum_{d|n} sigma(d), using A005187(d) =
 *            2d - popcount(d)
 * Range:     i8 n <= 119, i16 n <= 7559, i32 n <= 65537, i64 n <= 65537,
 *            i128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t sig_n = 1;   /* sigma(n) */
    seq_t sum_sig = 1; /* sum_{d|n} sigma(d) */
    idx_t m = n;
    for (idx_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            seq_t sp = 1, pw = 1, tot = 1;
            while (m % p == 0) {
                m /= p;
                pw *= (seq_t)p;
                sp += pw;
                tot += sp;
            }
            sig_n *= sp;
            sum_sig *= tot;
        }
    }
    if (m > 1) {
        seq_t sp = (seq_t)1 + (seq_t)m;
        sig_n *= sp;
        sum_sig *= ((seq_t)1 + sp);
    }
    seq_t popsum = 0;
    for (idx_t i = 1; i * i <= n; ++i) {
        if (n % i == 0) {
            popsum += (seq_t)__builtin_popcountll((unsigned long long)i);
            idx_t j = n / i;
            if (j != i)
                popsum += (seq_t)__builtin_popcountll((unsigned long long)j);
        }
    }
    return (seq_t)2 * sig_n - popsum - sum_sig;
}
