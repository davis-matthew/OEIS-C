/*
 * A255420  Ludic recurrence: Iterates of f(n) = A003309(n+1) starting from
 *          n=1.
 * https://oeis.org/A255420
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(0) = 1; a(n) = A003309(1+a(n-1)). The N-th ludic number is
 *            found by working the ludic sieve backwards: P_{N-1} = 1, P_{s-1}
 *            = P_s + floor((P_s-1)/(l_s-1)) + 1 for s = N-1..2, l_N = P_1 +
 *            1. When l_s > P_s, the step only adds 1, so the code needs the
 *            ludic numbers up to about N. It finds them wi...
 * Range:     u8 n <= 6, u16 n <= 8, u32 n <= 11, u64 n <= 11, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 11 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static void lr_fw_dec(uint32_t *t, size_t m, size_t p)
{
    while (p <= m) {
        t[p]--;
        p += p & (~p + 1);
    }
}

static size_t lr_fw_find(const uint32_t *t, size_t m, size_t top, uint64_t k)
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

static uint32_t *lr_vals = NULL; /* lr_vals[i] = l_{i+1}; l_1 = 1 */
static size_t lr_cnt = 0;
static uint64_t lr_built = 0;

/* all ludic numbers <= L */
static void lr_build(uint64_t L)
{
    size_t m = (size_t)(L - 1); /* positions 1..m hold values 2..L */
    uint32_t *t = (uint32_t *)malloc((m + 1) * sizeof(uint32_t));
    size_t cap = 1024, cnt = 0;
    uint32_t *out = (uint32_t *)malloc(cap * sizeof(uint32_t));
    size_t i, top;
    uint64_t rem = m;

    t[0] = 0;
    for (i = 1; i <= m; i++) t[i] = (uint32_t)(i & (~i + 1));
    top = 1;
    while (top * 2 <= m) top *= 2;

    out[cnt++] = 1;
    while (rem > 0) {
        size_t p = lr_fw_find(t, m, top, 1);
        uint64_t k = (uint64_t)p + 1;
        uint64_t idx;
        if (cnt == cap) {
            cap *= 2;
            out = (uint32_t *)realloc(out, cap * sizeof(uint32_t));
        }
        out[cnt++] = (uint32_t)k;
        lr_fw_dec(t, m, p);
        rem--;
        idx = k;
        while (idx <= rem) {
            size_t q = lr_fw_find(t, m, top, idx);
            lr_fw_dec(t, m, q);
            rem--;
            idx += k - 1;
        }
    }
    free(t);
    free(lr_vals);
    lr_vals = out;
    lr_cnt = cnt;
    lr_built = L;
}

/* N-th ludic number (N >= 1) */
static uint64_t ludic_nth(uint64_t N)
{
    uint64_t s0 = 0, s, P;
    if (N <= 1) return 1;
    for (;;) {
        /* find smallest s >= 2 with l_s > N - s, within known list */
        if (lr_cnt >= 2) {
            for (s = 2; s <= (uint64_t)lr_cnt; s++) {
                if (s >= N || (uint64_t)lr_vals[s - 1] > N - s) {
                    s0 = s;
                    break;
                }
            }
        }
        if (s0 != 0) break;
        {
            uint64_t L = N + 1000;
            if (L < lr_built * 2) L = lr_built * 2;
            lr_build(L);
        }
    }
    P = N - s0 + 1; /* P_{s0-1} */
    for (s = s0 - 1; s >= 2; s--) {
        uint64_t k = (uint64_t)lr_vals[s - 1];
        P = P + (P - 1) / (k - 1) + 1;
    }
    return P + 1;
}

static uint64_t memo_terms[64];
static idx_t memo_known = 0;

seq_t a(idx_t n)
{
    if (memo_known == 0) {
        memo_terms[0] = 1;
        memo_known = 1;
    }
    while (memo_known <= n && memo_known < 64) {
        memo_terms[memo_known] = ludic_nth(memo_terms[memo_known - 1] + 1);
        memo_known++;
    }
    return (seq_t)memo_terms[n < 63 ? n : 63];
}
