/*
 * A244317  n occurs A014138(n) times.
 * https://oeis.org/A244317
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(0) = 0; for n >= 1, the value n occurs A014138(n) =
 *            Sum_{k=1..n} Catalan(k) times, in increasing order (a(1)=1, then
 *            2 three times, 3 eight times, ...)
 * Range:     u8 n <= 99, u16 n <= 99, u32 n <= 99, u64 n <= 99, u128 n <= 99,
 *            big any n
 * Validated: partial, pass, 100 terms through n = 99 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    seq_t rem = (seq_t)(n - 1);
    seq_t cat = (seq_t)1;   /* Catalan(k-1) */
    seq_t sum = (seq_t)0;   /* partial sum of Catalan(1..k) */
    seq_t k = (seq_t)0;

    for (;;) {
        k++;
        cat = cat * (4 * k - 2) / (k + 1);
        sum += cat;
        if (rem < sum) return k;
        rem -= sum;
    }
}
