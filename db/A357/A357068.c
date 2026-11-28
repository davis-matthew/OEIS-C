/*
 * A357068  Decimal expansion of the limit of A357063(k)/3^(k-1) as k goes to
 *          infinity.
 * https://oeis.org/A357068
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, cons, more
 * Formula:   constant = 1 + Sum_{k>=1} A091840(k)/3^k; a(n) = n-th decimal
 *            digit (computed from truncated sum with bignum arithmetic)
 * Range:     u8 n <= 21, u16 n <= 21, u32 n <= 21, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 21 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

static int    *A091840_W = NULL;
static size_t  A091840_wlen = 0, A091840_wcap = 0;
static size_t *A091840_lens = NULL;
static size_t  A091840_nl = 0, A091840_lcap = 0;

static int A091840_push(int v)
{
    if (A091840_wlen == A091840_wcap) {
        size_t nc = A091840_wcap ? 2 * A091840_wcap : 1024;
        int *p = (int *)realloc(A091840_W, nc * sizeof(int));
        if (!p) return 0;
        A091840_W = p;
        A091840_wcap = nc;
    }
    A091840_W[A091840_wlen++] = v;
    return 1;
}

static size_t A091840_curl(void)
{
    const int *w = A091840_W;
    size_t len = A091840_wlen;
    size_t maxk = 1;
    if (len == 0) return 0;
    for (size_t L = 1; L <= len / 2 && len / L > maxk; ++L) {
        size_t pos = len - L;
        size_t k = 1;
        while (pos >= L) {
            size_t j;
            for (j = 0; j < L; ++j)
                if (w[pos - L + j] != w[pos + j]) break;
            if (j < L) break;
            ++k;
            pos -= L;
        }
        if (k > maxk) maxk = k;
    }
    return maxk;
}

static int A091840_gen_block(void)
{
    size_t start = A091840_wlen;
    size_t c = A091840_curl();
    if (!A091840_push((int)(c < 3 ? 3 : c))) return 0;
    for (;;) {
        c = A091840_curl();
        if (c < 3) break;
        if (!A091840_push((int)c)) return 0;
    }
    if (A091840_nl == A091840_lcap) {
        size_t nc = A091840_lcap ? 2 * A091840_lcap : 128;
        size_t *p = (size_t *)realloc(A091840_lens, nc * sizeof(size_t));
        if (!p) return 0;
        A091840_lens = p;
        A091840_lcap = nc;
    }
    A091840_lens[A091840_nl++] = A091840_wlen - start;
    return 1;
}

static uint64_t A091840_get(uint64_t n)
{
    while ((uint64_t)A091840_nl < n) {
        if (!A091840_gen_block()) return 0;
    }
    return (uint64_t)A091840_lens[n - 1];
}

static void A357068_mulsmall(uint32_t *x, size_t L, uint32_t m, uint64_t add)
{
    uint64_t carry = add;
    for (size_t i = 0; i < L; ++i) {
        uint64_t t = (uint64_t)x[i] * m + carry;
        x[i] = (uint32_t)t;
        carry = t >> 32;
    }
}

static int A357068_ge(const uint32_t *a, const uint32_t *b, size_t L)
{
    for (size_t i = L; i-- > 0;) {
        if (a[i] != b[i]) return a[i] > b[i];
    }
    return 1;
}

static void A357068_sub(uint32_t *a, const uint32_t *b, size_t L)
{
    int64_t borrow = 0;
    for (size_t i = 0; i < L; ++i) {
        int64_t t = (int64_t)a[i] - (int64_t)b[i] - borrow;
        if (t < 0) { t += ((int64_t)1 << 32); borrow = 1; } else borrow = 0;
        a[i] = (uint32_t)t;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (n == 1) return 1;
    uint64_t digits = (uint64_t)n - 1;       /* fractional digits needed */
    uint64_t K = digits * 21 / 10 + 40;
    size_t L = (size_t)(K * 1585 / 1000 / 32) + 4;
    uint32_t *N = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *D = (uint32_t *)calloc(L, sizeof(uint32_t));
    if (!N || !D) { free(N); free(D); return 0; }
    D[0] = 1;
    for (uint64_t k = 1; k <= K; ++k) {
        uint64_t v = A091840_get(k);
        A357068_mulsmall(N, L, 3, v);
        A357068_mulsmall(D, L, 3, 0);
    }
    /* N/D = sum A(k)/3^k < 1 (value 0.577...) */
    unsigned dig = 0;
    for (uint64_t i = 0; i < digits; ++i) {
        A357068_mulsmall(N, L, 10, 0);
        dig = 0;
        while (A357068_ge(N, D, L)) {
            A357068_sub(N, D, L);
            ++dig;
        }
    }
    free(N);
    free(D);
    return (seq_t)dig;
}
