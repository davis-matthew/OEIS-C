/*
 * A175040  Product of the n-th block of identical consecutive values of
 *          A072000.
 * https://oeis.org/A175040
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, less
 * Formula:   a(n) = (n-1)^(s(n) - s(n-1)), where s(0)=1 and s(k) is the k-th
 *            semiprime (A001358); computed by a spf sieve
 * Range:     u8 n <= 4, u16 n <= 10, u32 n <= 34, u64 n <= 134, u128 n <= 422,
 *            big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

seq_t a(idx_t n) {
    idx_t v = n - 1;
    idx_t limit = 64;
    idx_t sv = 0, sv1 = 0;
    for (;;) {
        idx_t *spf = (idx_t*)calloc((size_t)(limit + 1), sizeof(idx_t));
        if (!spf) return 0;
        for (idx_t i = 2; i <= limit; ++i) {
            if (spf[i] == 0) {
                for (idx_t j = i; j <= limit; j += i)
                    if (spf[j] == 0) spf[j] = i;
            }
        }
        idx_t cnt = 0;
        bool found = false;
        sv = (v == 0) ? 1 : 0;
        for (idx_t k = 4; k <= limit; ++k) {
            idx_t q = k / spf[k];
            if (q >= 2 && spf[q] == q) {
                ++cnt;
                if (cnt == v && v >= 1) sv = k;
                if (cnt == v + 1) { sv1 = k; found = true; break; }
            }
        }
        free(spf);
        if (found) break;
        limit *= 2;
    }
    idx_t L = sv1 - sv;
    seq_t base = (seq_t)v;
    seq_t r = 1;
    for (idx_t i = 0; i < L; ++i) r *= base;
    return r;
}
