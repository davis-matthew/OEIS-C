/*
 * A083568  Duplicate of A003121.
 * https://oeis.org/A083568
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = binomial(n+1,2)! * (1!*2!*...*(n-1)!) /
 *            (1!*3!*...*(2n-1)!), same as A003121(n)
 * Range:     i8 n <= 4, i16 n <= 5, i32 n <= 7, i64 n <= 9, i128 n <= 9,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 9 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static seq_t A003121_a(idx_t n) {
    if (n <= 1) return 1;
    idx_t m = n * (n + 1) / 2;
    long long *cnt = (long long *)calloc((size_t)m + 2, sizeof(long long));
    uint32_t *spf = (uint32_t *)calloc((size_t)m + 1, sizeof(uint32_t));
    idx_t i, k;

    cnt[m] += 1;
    for (i = 1; i < n; i++) cnt[i] += 1;
    for (i = 1; i <= n; i++) cnt[2 * i - 1] -= 1;
    for (k = m - 1; k >= 1; k--) cnt[k] += cnt[k + 1];

    for (k = 2; k <= m; k++) {
        if (spf[k] == 0) {
            spf[k] = (uint32_t)k;
            if (k <= m / k)
                for (idx_t j = k * k; j <= m; j += k)
                    if (spf[j] == 0) spf[j] = (uint32_t)k;
        }
    }

    for (k = m; k >= 2; k--) {
        if (spf[k] != k && cnt[k] != 0) {
            idx_t p = spf[k];
            cnt[p] += cnt[k];
            cnt[k / p] += cnt[k];
            cnt[k] = 0;
        }
    }

    seq_t r = 1;
    for (k = 2; k <= m; k++) {
        if (spf[k] == k) {
            for (long long e = 0; e < cnt[k]; e++) r *= (seq_t)k;
        }
    }
    free(cnt);
    free(spf);
    return r;
}

seq_t a(idx_t n) {
    return A003121_a(n);
}
