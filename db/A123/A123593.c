/*
 * A123593  Inverse binomial transform of lucky numbers (A000959).
 * https://oeis.org/A123593
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..n} (-1)^(n-k) * binomial(n,k) * A000959(k+1);
 *            lucky numbers computed by sieve
 * Range:     i8 n <= 7, i16 n <= 15, i32 n <= 29, i64 n <= 34, i128 n <= 34,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 34 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

/* Returns malloc'd array of first m lucky numbers (index 0 = first term). */
static uint64_t *A123593_lucky(uint64_t m) {
    uint64_t max_val = m * 16;
    if (max_val < 1000) max_val = 1000;
    for (;;) {
        uint64_t cnt = (max_val + 1) / 2;
        uint64_t *lk = (uint64_t *)malloc(cnt * sizeof(uint64_t));
        uint64_t i, k;
        for (i = 0; i < cnt; i++) lk[i] = 2 * i + 1;
        for (k = 1; k < cnt; k++) {
            uint64_t step = lk[k];
            uint64_t w;
            if (step > cnt || step > m) break;
            w = step - 1;
            for (i = step - 1; i < cnt; i++) {
                if ((i + 1) % step != 0) lk[w++] = lk[i];
            }
            cnt = w;
        }
        if (m <= cnt) return lk;
        free(lk);
        max_val *= 2;
    }
}

seq_t a(idx_t n) {
    uint64_t m = (uint64_t)n + 1;
    uint64_t *L = A123593_lucky(m);
    seq_t c = 1;
    seq_t sum = 0;
    idx_t k;
    for (k = 0; k <= n; k++) {
        seq_t term = c * (seq_t)L[k];
        if (((n - k) & 1) != 0) sum -= term;
        else sum += term;
        if (k < n) {
            c = c * (seq_t)(n - k) / (seq_t)(k + 1);
        }
    }
    free(L);
    return sum;
}
