/*
 * A192505  Non-ludic numbers that are prime numbers.
 * https://oeis.org/A192505
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime that is not a ludic number (ludic sieve +
 *            prime sieve, doubling limit)
 * Range:     u8 n <= 20, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

seq_t a(idx_t n) {
    size_t L = (size_t)n * 30 + 1000;
    for (;;) {
        unsigned char *comp = (unsigned char *)calloc(L + 1, 1);
        unsigned char *lud = (unsigned char *)calloc(L + 1, 1);
        uint32_t *v = (uint32_t *)malloc(sizeof(uint32_t) * (L + 1));
        size_t sz = 0, i, j;
        for (i = 2; i * i <= L; i++)
            if (!comp[i])
                for (j = i * i; j <= L; j += i) comp[j] = 1;
        for (i = 2; i <= L; i++) v[sz++] = (uint32_t)i;
        for (i = 0; i < sz; i++) {
            size_t k = v[i];
            if (i + k >= sz) break;
            size_t w = i + 1;
            for (j = i + 1; j < sz; j++) {
                if ((j - i) % k != 0) v[w++] = v[j];
            }
            sz = w;
        }
        for (i = 0; i < sz; i++) lud[v[i]] = 1;
        idx_t cnt = 0;
        uint64_t res = 0;
        for (i = 2; i <= L; i++) {
            if (!comp[i] && !lud[i]) {
                cnt++;
                if (cnt == n) { res = i; break; }
            }
        }
        free(comp); free(lud); free(v);
        if (res) return (seq_t)res;
        L *= 2;
    }
}
