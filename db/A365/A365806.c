/*
 * A365806  Numbers k such that A243071(k) is a square.
 * https://oeis.org/A365806
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th smallest value of A163511(m^2), m >= 0 (search over
 *            m < 2^21, then sort)
 * Range:     u8 n <= 11, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static int A365806_cmp(const void *x, const void *y)
{
    uint64_t p = *(const uint64_t *)x, q = *(const uint64_t *)y;
    return (p > q) - (p < q);
}

/* A163511 with a cap; returns 0 if the value exceeds the cap */
static uint64_t A365806_val(uint64_t n, const uint64_t *pr, uint64_t cap)
{
    if (n == 0) return 1;
    uint64_t pos[64];
    int cnt = 0;
    uint64_t bitpos = 1, t = n;
    while (t) {
        if (t & 1ULL) pos[cnt++] = bitpos;
        ++bitpos;
        t >>= 1;
    }
    uint64_t res = pr[cnt - 1];
    uint64_t prev = 0;
    for (int i = 0; i < cnt; ++i) {
        uint64_t e = pos[i] - prev - 1;
        for (uint64_t j = 0; j < e; ++j) {
            if (res > cap / pr[i]) return 0;
            res *= pr[i];
        }
        prev = pos[i];
    }
    return res;
}

static uint64_t *A365806_vals = NULL;
static size_t A365806_cnt = 0;

seq_t a(idx_t n)
{
    if (!A365806_vals) {
        uint64_t pr[64];
        int np = 0;
        for (uint64_t c = 2; np < 64; ++c) {
            bool ok = true;
            for (int i = 0; i < np && pr[i] * pr[i] <= c; ++i)
                if (c % pr[i] == 0) { ok = false; break; }
            if (ok) pr[np++] = c;
        }
        const uint64_t cap = 1000000000000ULL;
        const uint64_t M = 1ULL << 21;
        size_t capn = 1024;
        uint64_t *v = (uint64_t *)malloc(capn * sizeof(uint64_t));
        size_t c = 0;
        for (uint64_t m = 0; m < M; ++m) {
            uint64_t x = A365806_val(m * m, pr, cap);
            if (x) {
                if (c == capn) {
                    capn *= 2;
                    v = (uint64_t *)realloc(v, capn * sizeof(uint64_t));
                }
                v[c++] = x;
            }
        }
        qsort(v, c, sizeof(uint64_t), A365806_cmp);
        A365806_vals = v;
        A365806_cnt = c;
    }
    if (n < 1 || (size_t)(n - 1) >= A365806_cnt) return (seq_t)0;
    return (seq_t)A365806_vals[n - 1];
}
