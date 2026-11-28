/*
 * A152569  Terms in A005229 occurring exactly 3 times.
 * https://oeis.org/A152569
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   sorted values v that occur exactly 3 times in A005229, where
 *            A005229 is a(n) = a(a(n-2)) + a(n-a(n-2)), a(1) = a(2) = 1;
 *            found by computing A005229 up to a bound N and counting values v
 *            <= N/4 (whose counts are final), doubling N as needed
 * Range:     u8 n <= 19, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint32_t *terms_cache = 0;
static uint64_t terms_cnt = 0;

static void A152569_build(uint64_t need) {
    uint64_t N = 4096;
    for (;;) {
        uint32_t *s = (uint32_t *)malloc((size_t)(N + 1) * sizeof(uint32_t));
        uint32_t *c = (uint32_t *)calloc((size_t)(N + 1), sizeof(uint32_t));
        if (!s || !c) { free(s); free(c); return; }
        s[0] = 0; s[1] = 1; s[2] = 1;
        for (uint64_t k = 3; k <= N; k++) {
            uint64_t t = s[k - 2];
            s[k] = s[t] + s[k - t];
        }
        for (uint64_t k = 1; k <= N; k++) c[s[k]]++;
        uint64_t lim = N / 4;
        uint64_t cnt = 0;
        for (uint64_t v = 1; v <= lim; v++) if (c[v] == 3) cnt++;
        if (cnt >= need) {
            free(terms_cache);
            terms_cache = (uint32_t *)malloc((size_t)cnt * sizeof(uint32_t));
            if (terms_cache) {
                uint64_t j = 0;
                for (uint64_t v = 1; v <= lim; v++) if (c[v] == 3) terms_cache[j++] = (uint32_t)v;
                terms_cnt = cnt;
            } else terms_cnt = 0;
            free(s); free(c);
            return;
        }
        free(s); free(c);
        N *= 2;
    }
}

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    if (n > terms_cnt) A152569_build((uint64_t)n);
    if (n > terms_cnt) return (seq_t)0;
    return (seq_t)terms_cache[n - 1];
}
