/*
 * A062984  a(n) = M(C(n)), where M(n) is Mertens's function (A002321) and
 *          C(n) is Chowla's function (A048050).
 * https://oeis.org/A062984
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, sign
 * Formula:   a(n) = M(C(n)) where C(n) = sigma(n) - n - 1 (A048050, C(1)=0),
 *            M(m) = Sum_{k=1..m} mu(k); computed by a Moebius sieve up to
 *            C(n)
 * Range:     i8 n <= 2000, i16 n <= 2000, i32 n <= 2000, i64 n <= 2000,
 *            i128 n <= 2000, big any n
 * Validated: full, pass, 2000 terms through n = 2000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t A062984_chowla(uint64_t n) {
    if (n <= 2) return 0;
    uint64_t sum = 0;
    for (uint64_t i = 2; i <= n / i; ++i) {
        if (n % i == 0) {
            sum += i;
            uint64_t j = n / i;
            if (j != i) sum += j;
        }
    }
    return sum;
}

seq_t a(idx_t n) {
    uint64_t m = A062984_chowla((uint64_t)n);
    if (m == 0) return 0;
    signed char *mu = (signed char *)malloc(m + 1);
    unsigned char *comp = (unsigned char *)calloc(m + 1, 1);
    if (!mu || !comp) { free(mu); free(comp); return 0; }
    memset(mu, 1, m + 1);
    for (uint64_t p = 2; p <= m; ++p) {
        if (comp[p]) continue;
        for (uint64_t j = p; j <= m; j += p) {
            if (j != p) comp[j] = 1;
            mu[j] = (signed char)(-mu[j]);
        }
        if (p <= m / p) {
            uint64_t p2 = p * p;
            for (uint64_t j = p2; j <= m; j += p2) mu[j] = 0;
        }
    }
    long long total = 0;
    for (uint64_t k = 1; k <= m; ++k) total += mu[k];
    free(mu);
    free(comp);
    return (seq_t)total;
}
