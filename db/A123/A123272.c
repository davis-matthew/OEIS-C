/*
 * A123272  Number of primes between consecutive terms of A105575.
 * https://oeis.org/A123272
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = PrimePi(A105575(n+1)) - PrimePi(A105575(n)) - 1; computed
 *            by sieve. A prime p (>=5) is a term of A105575 iff
 *            floor(nextprime(p)/6) > floor(p/6)
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    size_t limit = 4096;
    for (;;) {
        unsigned char *comp = (unsigned char *)calloc(limit + 1, 1);
        if (!comp) return 0;
        for (size_t i = 2; i * i <= limit; ++i) {
            if (!comp[i]) {
                for (size_t j = i * i; j <= limit; j += i) comp[j] = 1;
            }
        }
        idx_t t = 0;
        uint64_t cnt = 0;
        size_t p = 5;
        bool found = false;
        uint64_t result = 0;
        while (p <= limit) {
            if (comp[p]) { ++p; continue; }
            size_t q = p + 1;
            while (q <= limit && comp[q]) ++q;
            if (q > limit) break;
            if (q / 6 > p / 6) {
                ++t;
                if (t == n + 1) { result = cnt; found = true; break; }
                cnt = 0;
            } else {
                ++cnt;
            }
            p = q;
        }
        free(comp);
        if (found) return (seq_t)result;
        limit *= 2;
    }
}
