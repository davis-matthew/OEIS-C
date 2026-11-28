/*
 * A325521  Difference sequence of A325428.
 * https://oeis.org/A325521
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A325428(n+1) - A325428(n); A325428 is the complement of
 *            A325427, computed by a sieve (k is excluded from A325427 if it
 *            equals 2x+1 or floor(3x/2) for an earlier member x)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t want = (size_t)n + 1;
    size_t limit = (size_t)n * 2 + 32;
    for (;;) {
        size_t sz = limit * 2 + 4;
        unsigned char *f = (unsigned char *)calloc(sz, 1);
        if (!f) abort();
        size_t count = 0;
        size_t prev = 0, cur = 0;
        int done = 0;
        for (size_t k = 1; k <= limit; ++k) {
            if (f[k]) {
                ++count;
                if (count == (size_t)n) prev = k;
                if (count == want) { cur = k; done = 1; break; }
            } else {
                f[2 * k + 1] = 1;
                size_t t = (3 * k) / 2;
                if (t > k) f[t] = 1;
            }
        }
        free(f);
        if (done) return (seq_t)(cur - prev);
        limit *= 2;
    }
}
