/*
 * A208129  First differences of A208128.
 * https://oeis.org/A208129
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A208128(n+1) - A208128(n); A208128 computed by a sieve
 *            over intervals (v2(m!), v2(m!)+v2(m)]
 * Range:     u8 n <= 68, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static idx_t *A208128_list = 0;
static idx_t A208128_found = 0;

static void A208128_build(idx_t L) {
    unsigned char *cnt = (unsigned char *)calloc((size_t)L + 2, 1);
    idx_t m;
    idx_t k;
    idx_t c = 0;
    if (!cnt) return;
    for (m = 1;; ++m) {
        idx_t D = m - (idx_t)__builtin_popcountll(m);
        idx_t t, j, hi;
        if (D >= L) break;
        t = (idx_t)__builtin_ctzll(m);
        hi = D + t;
        if (hi > L) hi = L;
        for (j = D + 1; j <= hi; ++j) cnt[j]++;
    }
    for (k = 1; k <= L; ++k) if (cnt[k] == 3) c++;
    free(A208128_list);
    A208128_list = (idx_t *)malloc(((size_t)c + 1) * sizeof(idx_t));
    if (!A208128_list) { free(cnt); A208128_found = 0; return; }
    c = 0;
    for (k = 1; k <= L; ++k) if (cnt[k] == 3) A208128_list[c++] = k;
    A208128_found = c;
    free(cnt);
}

static idx_t A208128_get(idx_t n) {
    static idx_t L = 0;
    if (n == 0) return 0;
    while (n > A208128_found) {
        L = (L == 0) ? 4096 : L * 2;
        A208128_build(L);
        if (A208128_found == 0 && !A208128_list) return 0;
    }
    return A208128_list[n - 1];
}

seq_t a(idx_t n) {
    idx_t hi = A208128_get(n + 1);
    idx_t lo = A208128_get(n);
    return (seq_t)hi - (seq_t)lo;
}
