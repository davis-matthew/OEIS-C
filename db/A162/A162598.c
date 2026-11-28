/*
 * A162598  Ordinal transform of A265332.
 * https://oeis.org/A162598
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = number of k <= n with b(k) = b(n), where b(1) = 1 and
 *            b(n) = A051135(n) for n > 1 (A051135(n) = number of times n
 *            appears in A004001, with A004001(1) = A004001(2) = 1, A004001(n)
 *            = A004001(A004001(n-1)) + A004001(n-A004001(n-1)))
 * Range:     u8 n <= 503, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint32_t *ord_tab = NULL;
static size_t ord_len = 0;

static void build_ord(size_t N)
{
    size_t cap = 4 * N + 16;
    uint32_t *h = (uint32_t *)malloc(cap * sizeof(uint32_t));
    uint32_t *cnt = (uint32_t *)calloc(N + 3, sizeof(uint32_t));
    uint32_t *seen = (uint32_t *)calloc(N + 3, sizeof(uint32_t));
    uint32_t *res = (uint32_t *)calloc(N + 2, sizeof(uint32_t));
    if (!h || !cnt || !seen || !res) abort();
    h[1] = 1; h[2] = 1;
    cnt[1] = 2;
    size_t len = 2, maxv = 1;
    while (maxv <= N) {
        size_t k = len + 1;
        if (k + 2 >= cap) {
            cap *= 2;
            h = (uint32_t *)realloc(h, cap * sizeof(uint32_t));
            if (!h) abort();
        }
        size_t p = h[k - 1];
        size_t v = (size_t)h[p] + h[k - p];
        h[k] = (uint32_t)v;
        len = k;
        cnt[v]++;
        if (v > maxv) maxv = v;
    }
    for (size_t k = 1; k <= N; k++) {
        size_t b = (k == 1) ? 1 : cnt[k];
        seen[b]++;
        res[k] = seen[b];
    }
    free(h); free(cnt); free(seen);
    if (ord_tab) free(ord_tab);
    ord_tab = res;
    ord_len = N;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if ((size_t)n > ord_len) {
        size_t N = 1024;
        while (N < (size_t)n) N *= 2;
        build_ord(N);
    }
    return (seq_t)ord_tab[(size_t)n];
}
