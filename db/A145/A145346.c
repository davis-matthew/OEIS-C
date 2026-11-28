/*
 * A145346  A145312(n)/1440.
 * https://oeis.org/A145346
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (n+1)*(n+2)*sigma_3(n+2)/6, i.e. A145312(n)/1440
 * Range:     u8 n <= 2, u16 n <= 11, u32 n <= 32, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 32 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t m = n + 2;
    idx_t mm = m;
    seq_t sig = 1;
    for (idx_t p = 2; p * p <= mm; p++) {
        if (mm % p == 0) {
            seq_t pc = (seq_t)p * (seq_t)p * (seq_t)p;
            seq_t power = 1;
            seq_t term = 1;
            while (mm % p == 0) {
                mm /= p;
                power *= pc;
                term += power;
            }
            sig *= term;
        }
    }
    if (mm > 1) {
        seq_t c = (seq_t)mm;
        sig *= (1 + c * c * c);
    }
    seq_t t = (seq_t)(m - 1) * (seq_t)m / 2;
    if (t % 3 == 0) t /= 3;
    else sig /= 3;
    return t * sig;
}
