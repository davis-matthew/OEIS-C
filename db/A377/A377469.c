/*
 * A377469  a(n) = (A003309(n)-1)*a(n-1) (n > 1), a(1) = 1, where A003309 are
 *          the ludic numbers.
 * https://oeis.org/A377469
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A003309(n)-1)*a(n-1) for n > 1, a(1) = 1, i.e. a(n) =
 *            Product_{k=2..n} (A003309(k)-1); ludic numbers via a
 *            Fenwick-tree sieve
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 11, u64 n <= 17, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 21 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static void A003309_fw_dec(uint32_t *t, size_t m, size_t p)
{
    while (p <= m) {
        t[p]--;
        p += p & (~p + 1);
    }
}

static size_t A003309_fw_find(const uint32_t *t, size_t m, size_t top, uint64_t k)
{
    size_t pos = 0;
    size_t step;
    for (step = top; step > 0; step >>= 1) {
        size_t nx = pos + step;
        if (nx <= m && t[nx] < k) {
            pos = nx;
            k -= t[nx];
        }
    }
    return pos + 1;
}

static uint64_t *A003309_vals = NULL;
static size_t A003309_cnt = 0;
static uint64_t A003309_built = 0;

static void A003309_build(uint64_t L)
{
    size_t m = (size_t)(L - 1);
    uint32_t *t = (uint32_t *)malloc((m + 1) * sizeof(uint32_t));
    uint64_t *out = (uint64_t *)malloc((m + 2) * sizeof(uint64_t));
    size_t i, top, cnt = 0;
    uint64_t rem = m;

    t[0] = 0;
    for (i = 1; i <= m; i++) t[i] = (uint32_t)(i & (~i + 1));
    top = 1;
    while (top * 2 <= m) top *= 2;

    out[cnt++] = 1;
    while (rem > 0) {
        size_t p = A003309_fw_find(t, m, top, 1);
        uint64_t k = (uint64_t)p + 1;
        uint64_t idx;
        out[cnt++] = k;
        A003309_fw_dec(t, m, p);
        rem--;
        idx = k;
        while (idx <= rem) {
            size_t q = A003309_fw_find(t, m, top, idx);
            A003309_fw_dec(t, m, q);
            rem--;
            idx += k - 1;
        }
    }
    free(t);
    free(A003309_vals);
    A003309_vals = out;
    A003309_cnt = cnt;
    A003309_built = L;
}

static uint64_t A003309_get(idx_t n)
{
    while ((idx_t)A003309_cnt < n) {
        uint64_t L = (uint64_t)n * 20 + 100;
        if (L < A003309_built * 2) L = A003309_built * 2;
        A003309_build(L);
    }
    return A003309_vals[n - 1];
}

seq_t a(idx_t n)
{
    seq_t r = 1;
    idx_t k;
    for (k = 2; k <= n; k++) {
        r *= (seq_t)(A003309_get(k) - 1);
    }
    return r;
}
