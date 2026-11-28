/*
 * A023674  Convolution of A014306 (starting 0,0,1,1,0,1,1,1,1,...) and
 *          primes.
 * https://oeis.org/A023674
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=2..n} A014306(k)*prime(n+1-k), computed with a
 *            sieve for the primes; A014306(k) = 0 iff k is tetrahedral (k =
 *            m(m+1)(m+2)/6)
 * Range:     u8 n <= 15, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>

seq_t a(idx_t n) {
    if (n < 2) return 0;
    idx_t cnt = n - 1;  /* primes p(1..n-1) needed */
    double dn = (double)cnt + 6.0;
    idx_t limit = (idx_t)(dn * (log(dn) + log(log(dn)))) + 20;
    unsigned char *comp = (unsigned char *)calloc((size_t)limit + 1, 1);
    uint32_t *pr = (uint32_t *)malloc(sizeof(uint32_t) * ((size_t)cnt + 1));
    idx_t c = 0;
    for (idx_t i = 2; i <= limit && c < cnt; i++) {
        if (!comp[i]) {
            pr[++c] = (uint32_t)i;
            for (idx_t j = i * i; j <= limit && i <= limit / i; j += i) comp[j] = 1;
        }
    }
    seq_t total = 0;
    for (idx_t i = 1; i <= cnt; i++) total += (seq_t)pr[i];
    /* subtract terms where k is tetrahedral, k >= 2 (k = 4, 10, 20, ...) */
    for (idx_t m = 2;; m++) {
        unsigned __int128 t = (unsigned __int128)m * (m + 1) * (m + 2) / 6;
        if (t > n) break;
        idx_t k = (idx_t)t;
        total -= (seq_t)pr[n + 1 - k];
    }
    free(comp);
    free(pr);
    return total;
}
