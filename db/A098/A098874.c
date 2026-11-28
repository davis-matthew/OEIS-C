/*
 * A098874  Where A098018(k)=-n.
 * https://oeis.org/A098874
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k with A098018(k) = -n, where A098018(k) =
 *            Sum_{d|k, d>=2} mu(d-1); computed by a doubling sieve search
 * Range:     u8 n <= 7, u16 n <= 18, u32 n <= 37, u64 n <= 37, u128 n <= 37,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 37 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static idx_t A098874_cache[128];

static idx_t A098874_search(long long n)
{
    size_t L = (size_t)1 << 16;
    for (;;) {
        int8_t *mu = (int8_t *)malloc(L + 1);
        uint8_t *comp = (uint8_t *)calloc(L + 1, 1);
        int16_t *f = (int16_t *)calloc(L + 1, sizeof(int16_t));
        if (!mu || !comp || !f) abort();
        for (size_t i = 0; i <= L; i++) mu[i] = 1;
        mu[0] = 0;
        for (size_t i = 2; i <= L; i++) {
            if (!comp[i]) {
                for (size_t j = i; j <= L; j += i) {
                    if (j > i) comp[j] = 1;
                    mu[j] = (int8_t)(-mu[j]);
                }
                if (i <= L / i) {
                    size_t sq = i * i;
                    for (size_t j = sq; j <= L; j += sq) mu[j] = 0;
                }
            }
        }
        for (size_t d = 2; d <= L; d++) {
            int m = mu[d - 1];
            if (m) {
                for (size_t k = d; k <= L; k += d) f[k] = (int16_t)(f[k] + m);
            }
        }
        idx_t found = 0;
        for (size_t k = 1; k <= L; k++) {
            if (f[k] == -n) { found = (idx_t)k; break; }
        }
        free(mu);
        free(comp);
        free(f);
        if (found) return found;
        L *= 2;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (n < 128) {
        if (!A098874_cache[n]) A098874_cache[n] = A098874_search((long long)n);
        return (seq_t)A098874_cache[n];
    }
    return (seq_t)A098874_search((long long)n);
}
