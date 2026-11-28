/*
 * A103393  Semiprimes in A103373.
 * https://oeis.org/A103393
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   search: walk b(i) = b(i-5) + b(i-6), b(1..6) = 1 (A103373), keep
 *            the distinct values with bigomega(b) = 2 (A001358); a(n) is the
 *            n-th such value
 * Range:     u8 n <= 12, u16 n <= 22, u32 n <= 36, u64 n <= 36, u128 n <= 36,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 36 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

/* true iff x has exactly two prime factors counted with multiplicity */
static bool A103393_is_semiprime(seq_t x)
{
    int count = 0;
    seq_t t = x;
    if (t < 4) return false;
    while (t % 2 == 0) {
        t /= 2;
        if (++count > 2) return false;
    }
    while (t % 3 == 0) {
        t /= 3;
        if (++count > 2) return false;
    }
    {
        seq_t d = 5;
        seq_t step = 2;
        while (d <= t / d) {
            while (t % d == 0) {
                t /= d;
                if (++count > 2) return false;
            }
            if (count == 2 && t > 1) return false;
            d += step;
            step = (step == 2) ? 4 : 2;
        }
    }
    if (t > 1) count++;
    return count == 2;
}

seq_t a(idx_t n)
{
    seq_t buf[6];
    seq_t prev = 0;
    idx_t found = 0;
    for (idx_t i = 1; ; i++) {
        seq_t cur;
        if (i <= 6) cur = 1;
        else cur = buf[(i + 1) % 6] + buf[i % 6];   /* b(i-5) + b(i-6) */
        buf[i % 6] = cur;
        if (i > 1 && cur == prev) continue;          /* skip repeated values */
        prev = cur;
        if (A103393_is_semiprime(cur)) {
            found++;
            if (found == n) return cur;
        }
    }
}
