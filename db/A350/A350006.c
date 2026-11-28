/*
 * A350006  a(n) is the smallest ludic number L(k) such that the n-th
 *          difference of (L(k), ..., L(k+n)) is zero, where L is A003309;
 *          a(n) = 0 if no such number exists.
 * https://oeis.org/A350006
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, more
 * Formula:   search. Sieve the ludic numbers L (A003309), then a(n) = L(k)
 *            for the smallest k with Sum_{j=0..n} (-1)^j*binomial(n,j)*L(k+j)
 *            = 0; if none is found below the search limit, return 0. The
 *            sieve limit doubles until a match turns up
 * Range:     u8 n <= 6, u16 n <= 12, u32 n <= 20, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 20 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static void A350006_fw_dec(uint32_t *t, size_t m, size_t p)
{
    while (p <= m) {
        t[p]--;
        p += p & (~p + 1);
    }
}

static size_t A350006_fw_find(const uint32_t *t, size_t m, size_t top, uint64_t k)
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

static uint32_t *A350006_vals = NULL;
static size_t A350006_cnt = 0;
static size_t A350006_ocap = 0;
static uint64_t A350006_built = 0;

static void A350006_push(uint32_t v)
{
    if (A350006_cnt == A350006_ocap) {
        A350006_ocap = A350006_ocap ? A350006_ocap * 2 : 4096;
        A350006_vals = (uint32_t *)realloc(A350006_vals, A350006_ocap * sizeof(uint32_t));
    }
    A350006_vals[A350006_cnt++] = v;
}

/* ludic numbers <= N (N >= 5) */
static void A350006_build(uint64_t N)
{
    size_t cap = (size_t)(N / 3 + 4);
    uint32_t *arr = (uint32_t *)malloc(cap * sizeof(uint32_t));
    size_t len = 0;
    uint64_t v = 5;

    A350006_cnt = 0;
    A350006_push(1);
    A350006_push(2);
    A350006_push(3);
    /* list after sieving by 2 and 3: numbers = +-1 mod 6, >= 5 */
    while (v <= N) {
        arr[len++] = (uint32_t)v;
        v += (v % 6 == 5) ? 2 : 4;
    }

    /* phase 1: linear compaction for small k */
    while (len > 0) {
        uint32_t k = arr[0];
        size_t i, j = 0;
        uint32_t c = 0;
        if (k > 64) break;
        A350006_push(k);
        for (i = 1; i < len; i++) {
            c++;
            if (c == k) { c = 0; continue; }
            arr[j++] = arr[i];
        }
        len = j;
    }

    /* phase 2: Fenwick tree over the remaining positions */
    if (len > 0) {
        size_t m = len, i, top;
        uint64_t rem = m;
        uint32_t *t = (uint32_t *)malloc((m + 1) * sizeof(uint32_t));
        t[0] = 0;
        for (i = 1; i <= m; i++) t[i] = (uint32_t)(i & (~i + 1));
        top = 1;
        while (top * 2 <= m) top *= 2;
        while (rem > 0) {
            size_t p = A350006_fw_find(t, m, top, 1);
            uint64_t k = arr[p - 1];
            uint64_t idx;
            A350006_push((uint32_t)k);
            A350006_fw_dec(t, m, p);
            rem--;
            idx = k;
            while (idx <= rem) {
                size_t q = A350006_fw_find(t, m, top, idx);
                A350006_fw_dec(t, m, q);
                rem--;
                idx += k - 1;
            }
        }
        free(t);
    }
    free(arr);
    A350006_built = N;
}

#define A350006_MAXN 64
static uint64_t A350006_res[A350006_MAXN];
static bool A350006_known[A350006_MAXN];

seq_t a(idx_t n)
{
    const uint64_t CAP = (uint64_t)1 << 26;
    __int128 binom[A350006_MAXN + 1];
    size_t nn, j, k, start = 0;

    if (n >= A350006_MAXN) return (seq_t)0;
    if (A350006_known[n]) return (seq_t)A350006_res[n];
    nn = (size_t)n;

    binom[0] = 1;
    for (j = 1; j <= nn; j++)
        binom[j] = binom[j - 1] * (__int128)(nn - j + 1) / (__int128)j;

    if (A350006_built == 0) A350006_build((uint64_t)1 << 22);

    for (;;) {
        uint64_t L;
        for (k = start; k + nn < A350006_cnt; k++) {
            __int128 s = 0;
            const uint32_t *w = A350006_vals + k;
            for (j = 0; j <= nn; j++) {
                __int128 term = binom[j] * (__int128)w[j];
                if (j & 1) s -= term; else s += term;
            }
            if (s == 0) {
                A350006_res[n] = A350006_vals[k];
                A350006_known[n] = true;
                return (seq_t)A350006_res[n];
            }
        }
        if (A350006_cnt > nn) start = A350006_cnt - nn;
        if (A350006_built >= CAP) {
            A350006_res[n] = 0;
            A350006_known[n] = true;
            return (seq_t)0;
        }
        L = A350006_built * 2;
        if (L > CAP) L = CAP;
        A350006_build(L);
    }
}
