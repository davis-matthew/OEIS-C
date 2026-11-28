/*
 * A316114  Distinct terms in A274016.
 * https://oeis.org/A316114
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th smallest distinct value among A274016(m), m >= 2;
 *            computed by search (evaluate A274016 for m up to a doubling
 *            bound, collect distinct values, sort via bitmap)
 * Range:     u8 n <= 61, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static bool A316114_repr(uint64_t rem, uint64_t c)
{
    for (uint64_t d = 1; d <= c; ++d) {
        if (d * d * d < rem) continue;
        if (rem % d) continue;
        uint64_t r1 = rem / d;
        for (uint64_t e = 1; e <= d; ++e) {
            if (e * e < r1) continue;
            if (r1 % e == 0 && r1 / e <= e) return true;
        }
    }
    return false;
}

static uint64_t A316114_val(uint64_t n)
{
    uint64_t a = 1;
    while (2 * a * a * a < n) ++a;
    for (; a < n; ++a) {
        for (uint64_t b = 1; b <= a && a * b < n; ++b) {
            if (a * b * b + b * b * b < n) continue;
            for (uint64_t c = 1; c <= b; ++c) {
                uint64_t p = a * b * c;
                if (p >= n) break;
                uint64_t rem = n - p;
                if (rem > c * c * c) continue;
                if (A316114_repr(rem, c)) return p;
            }
        }
    }
    return n - 1;
}

static uint64_t *A316114_vals = 0;
static uint64_t A316114_cnt = 0;

seq_t a(idx_t n)
{
    uint64_t k = (uint64_t)n;
    if (k < 1) return 0;
    if (k <= A316114_cnt) return (seq_t)A316114_vals[k - 1];
    uint64_t N = 256;
    for (;;) {
        unsigned char *mark = (unsigned char *)calloc(N + 1, 1);
        for (uint64_t m = 2; m <= N; ++m) mark[A316114_val(m)] = 1;
        uint64_t lim = N / 2, cnt = 0;
        for (uint64_t v = 1; v <= lim; ++v) cnt += mark[v];
        if (cnt >= k) {
            free(A316114_vals);
            A316114_vals = (uint64_t *)malloc(cnt * sizeof(uint64_t));
            uint64_t j = 0;
            for (uint64_t v = 1; v <= lim; ++v)
                if (mark[v]) A316114_vals[j++] = v;
            A316114_cnt = cnt;
            free(mark);
            return (seq_t)A316114_vals[k - 1];
        }
        free(mark);
        N *= 2;
    }
}
