/*
 * A167887  n-th single or isolated number plus n-th non-single or nonisolated
 *          number.
 * https://oeis.org/A167887
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A167706(n) + A167707(n); computed by sieve: A167706 =
 *            isolated primes and averages of twin primes, A167707 = 0 and all
 *            other numbers
 * Range:     u8 n <= 33, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t bound = 20ULL * (uint64_t)n + 100ULL;
    while (true) {
        size_t lim = (size_t)bound;
        uint8_t *pr = (uint8_t *)malloc(lim + 3);
        uint8_t *fl = (uint8_t *)calloc(lim + 1, 1);
        if (!pr || !fl) { free(pr); free(fl); return (seq_t)0; }
        for (size_t i = 0; i < lim + 3; ++i) pr[i] = (i >= 2);
        for (size_t i = 2; i * i < lim + 3; ++i)
            if (pr[i])
                for (size_t j = i * i; j < lim + 3; j += i) pr[j] = 0;
        for (size_t p = 2; p <= lim; ++p) {
            if (!pr[p]) continue;
            bool tw = (p > 2 && pr[p - 2]) || pr[p + 2];
            if (!tw) fl[p] = 1;
            if (pr[p + 2] && p + 1 <= lim) fl[p + 1] = 1;
        }
        idx_t cs = 0, cc = 0;
        seq_t s = 0, c = 0;
        bool fs = false, fc = false;
        for (size_t x = 0; x <= lim; ++x) {
            if (fl[x]) {
                if (!fs && ++cs == n) { s = (seq_t)x; fs = true; }
            } else {
                if (!fc && ++cc == n) { c = (seq_t)x; fc = true; }
            }
            if (fs && fc) break;
        }
        free(pr);
        free(fl);
        if (fs && fc) return s + c;
        bound <<= 1;
    }
}
