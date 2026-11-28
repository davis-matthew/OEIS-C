/*
 * A177716  The k-th prime repeated A073124(k) times, k = 1,2,3....
 * https://oeis.org/A177716
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less
 * Formula:   a(n) = prime(k) where k is the least index with sum_{j<=k}
 *            A073124(j) >= n; A073124(j) = prime(1+prime(j)) -
 *            prime(prime(j)). Computed with a sieve and prefix sums
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n) {
    static uint32_t *pr = NULL;
    static uint64_t *cum = NULL;
    static size_t pc = 0, K = 0;
    static bool init = false;
    const size_t LIMIT = 2000000;

    if (!init) {
        unsigned char *s = (unsigned char*)calloc(LIMIT + 1, 1);
        if (!s) return 0;
        pr = (uint32_t*)malloc(sizeof(uint32_t) * (LIMIT / 5));
        if (!pr) { free(s); return 0; }
        for (size_t i = 2; i <= LIMIT; ++i) {
            if (!s[i]) {
                pr[pc++] = (uint32_t)i;
                if (i <= LIMIT / i)
                    for (size_t j = i * i; j <= LIMIT; j += i) s[j] = 1;
            }
        }
        free(s);
        /* need prime(prime(k)+1): index prime(k)+1 <= pc */
        size_t cnt = 0;
        while (cnt < pc && (size_t)pr[cnt] + 1 <= pc) cnt++;
        K = cnt;
        cum = (uint64_t*)malloc(sizeof(uint64_t) * (K + 1));
        if (!cum) return 0;
        cum[0] = 0;
        for (size_t k = 1; k <= K; ++k) {
            size_t p = pr[k - 1];
            cum[k] = cum[k - 1] + (uint64_t)(pr[p] - pr[p - 1]);
        }
        init = true;
    }

    if (n < 1 || (uint64_t)n > cum[K]) return 0;
    /* least k with cum[k] >= n */
    size_t lo = 1, hi = K;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (cum[mid] >= (uint64_t)n) hi = mid;
        else lo = mid + 1;
    }
    return (seq_t)pr[lo - 1];
}
