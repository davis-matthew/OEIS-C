/*
 * A107800  a(n) = number of distinct primes dividing A006049(n) (and dividing
 *          A006049(n)+1).
 * https://oeis.org/A107800
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001221(A006049(n)); search: A006049(n) is the n-th k
 *            with omega(k) = omega(k+1), found with an omega sieve
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    uint64_t limit = 1024;
    for (;;) {
        uint64_t i, m;
        uint8_t *w = (uint8_t *)malloc((size_t)(limit + 2));
        idx_t count = 0;
        if (!w) return 0;
        for (i = 0; i <= limit + 1; i++) w[i] = 0;
        for (i = 2; i <= limit + 1; i++) {
            if (w[i] == 0) {
                for (m = i; m <= limit + 1; m += i) w[m]++;
            }
        }
        for (i = 1; i <= limit; i++) {
            if (w[i] == w[i + 1]) {
                count++;
                if (count == n) {
                    seq_t r = (seq_t)(unsigned)w[i];
                    free(w);
                    return r;
                }
            }
        }
        free(w);
        limit *= 2;
    }
}
