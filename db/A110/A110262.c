/*
 * A110262  Where records occur in A110261.
 * https://oeis.org/A110262
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m such that A110261(m) > A110261(k) for all k < m;
 *            found by scanning m upward and computing A110261(m) directly
 * Range:     u8 n <= 65, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

static seq_t A110261_a(idx_t n)
{
    if (n < 1) return 0;
    idx_t *vals = NULL;
    size_t cap = 0, sz = 0;
    for (idx_t k = 1; k <= n; ) {
        idx_t v = n / k;
        idx_t last = n / v;
        if (sz == cap) {
            cap = cap ? cap << 1 : 16;
            idx_t *tmp = (idx_t *)realloc(vals, cap * sizeof(idx_t));
            if (!tmp) { free(vals); return 0; }
            vals = tmp;
        }
        vals[sz++] = v;
        k = last + 1;
    }
    size_t range = (size_t)n * 2 + 1;
    uint8_t *present = (uint8_t *)calloc(range, 1);
    if (!present) { free(vals); return 0; }
    seq_t count = 0;
    for (size_t i = 0; i < sz; ++i) {
        idx_t vi = vals[i];
        for (size_t j = i; j < sz; ++j) {
            size_t sum = (size_t)vi + (size_t)vals[j];
            if (!present[sum]) {
                present[sum] = 1;
                ++count;
            }
        }
    }
    free(vals);
    free(present);
    return count;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    seq_t best = 0;
    idx_t cnt = 0;
    for (idx_t m = 1; ; ++m) {
        seq_t v = A110261_a(m);
        if (v > best) {
            best = v;
            ++cnt;
            if (cnt == n) return (seq_t)m;
        }
    }
}
