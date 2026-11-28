/*
 * A103399  Semiprimes in A103379.
 * https://oeis.org/A103399
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th distinct value v of A103379 (b(k) = b(k-11) +
 *            b(k-12), b(1..12) = 1) that is a semiprime (A001358); found by
 *            generating b and trial-dividing
 * Range:     u8 n <= 12, u16 n <= 22, u32 n <= 37, u64 n <= 37, u128 n <= 37,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 37 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static bool A103399_is_semiprime(seq_t t)
{
    int count = 0;
    if (t < 4) return false;
    for (seq_t d = 2; d * d <= t; d++) {
        while (t % d == 0) {
            count++;
            t /= d;
            if (count > 2) return false;
        }
    }
    if (t > 1) count++;
    return count == 2;
}

seq_t a(idx_t n)
{
    seq_t w[12];
    for (int j = 0; j < 12; j++) w[j] = 1;
    seq_t last = 1;
    idx_t found = 0;
    for (idx_t i = 12; ; i++) {
        int p = (int)(i % 12);
        int q = (int)((i + 1) % 12);
        seq_t v = w[p] + w[q];
        w[p] = v;
        if (v != last) {
            last = v;
            if (A103399_is_semiprime(v)) {
                found++;
                if (found == n) return v;
            }
        }
    }
}
