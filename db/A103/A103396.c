/*
 * A103396  Semiprimes in A103376.
 * https://oeis.org/A103396
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th distinct value of A103376 that is a semiprime
 *            (A001358); A103376: a(1..9) = 1, a(n) = a(n-8) + a(n-9). Found
 *            by generating the recurrence and testing each value by trial
 *            division
 * Range:     u8 n <= 12, u16 n <= 25, u32 n <= 36, u64 n <= 37, u128 n <= 37,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 37 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static bool A103396_is_prime(seq_t q)
{
    if (q < 2) return false;
    for (seq_t e = 2; e <= q / e; e++)
        if (q % e == 0) return false;
    return true;
}

static bool A103396_is_semiprime(seq_t v)
{
    if (v < 4) return false;
    for (seq_t d = 2; d <= v / d; d++) {
        if (v % d == 0)
            return A103396_is_prime(v / d);
    }
    return false;
}

seq_t a(idx_t n)
{
    seq_t r[9];
    for (int i = 0; i < 9; i++) r[i] = 1;
    seq_t last = 1;
    idx_t found = 0;
    idx_t pos = 0; /* ring position holding a(k-9) */
    for (;;) {
        seq_t v = r[pos] + r[(pos + 1) % 9]; /* a(k-9) + a(k-8) */
        if (v < last) return (seq_t)0;       /* overflow in fixed-width seq_t */
        r[pos] = v;
        pos = (pos + 1) % 9;
        if (v != last) {
            last = v;
            if (A103396_is_semiprime(v)) {
                found++;
                if (found == n) return v;
            }
        }
    }
}
