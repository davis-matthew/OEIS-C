/*
 * A154891  Where records occurs in A154804.
 * https://oeis.org/A154891
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th position where A154804 sets a new record, i.e.
 *            A154804(a(n)) > A154804(k) for all k < a(n). A154804(m) for all
 *            m <= N is computed at once by self-convolving the odd "prime or
 *            1" indicator with an NTT (mod 998244353), then the records are
 *            scanned; N is doubled as needed
 * Range:     u8 n <= 22, u16 n <= 101, u32 n <= 207, u64 n <= 207,
 *            u128 n <= 207, big any n
 * Validated: full, pass, 207 terms through n = 207 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define A154891_MOD 998244353u
#define A154891_G   3u

static uint64_t *A154891_rec = NULL;
static size_t    A154891_rec_cnt = 0;

static uint32_t A154891_pw(uint32_t b, uint64_t e)
{
    uint64_t r = 1, x = b;
    while (e) {
        if (e & 1) r = r * x % A154891_MOD;
        x = x * x % A154891_MOD;
        e >>= 1;
    }
    return (uint32_t)r;
}

static void A154891_ntt(uint32_t *a, size_t n, uint32_t *wt, int inv)
{
    size_t i, j, k, len;
    for (i = 1, j = 0; i < n; i++) {
        size_t bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) { uint32_t t = a[i]; a[i] = a[j]; a[j] = t; }
    }
    for (len = 2; len <= n; len <<= 1) {
        size_t h = len >> 1;
        uint32_t w = A154891_pw(A154891_G, (A154891_MOD - 1) / len);
        if (inv) w = A154891_pw(w, A154891_MOD - 2);
        wt[0] = 1;
        for (k = 1; k < h; k++) wt[k] = (uint32_t)((uint64_t)wt[k - 1] * w % A154891_MOD);
        for (i = 0; i < n; i += len) {
            uint32_t *p = a + i, *q = a + i + h;
            for (k = 0; k < h; k++) {
                uint32_t u = p[k];
                uint32_t v = (uint32_t)((uint64_t)q[k] * wt[k] % A154891_MOD);
                uint32_t s = u + v; if (s >= A154891_MOD) s -= A154891_MOD;
                uint32_t d = u + A154891_MOD - v; if (d >= A154891_MOD) d -= A154891_MOD;
                p[k] = s; q[k] = d;
            }
        }
    }
    if (inv) {
        uint64_t ni = A154891_pw((uint32_t)(n % A154891_MOD), A154891_MOD - 2);
        for (i = 0; i < n; i++) a[i] = (uint32_t)((uint64_t)a[i] * ni % A154891_MOD);
    }
}

/* Compute records of A154804(m) for m = 1..N; returns false on failure. */
static bool A154891_build(uint64_t N)
{
    size_t L = (size_t)(2 * N);
    size_t sz = 1;
    size_t i, j;
    while (sz < 2 * (size_t)N) sz <<= 1;

    unsigned char *comp = (unsigned char *)calloc(L + 1, 1);
    uint32_t *f = (uint32_t *)calloc(sz, sizeof(uint32_t));
    uint32_t *wt = (uint32_t *)malloc((sz / 2 + 1) * sizeof(uint32_t));
    uint64_t *rec = (uint64_t *)malloc(((size_t)N + 1) * sizeof(uint64_t));
    if (!comp || !f || !wt || !rec) {
        free(comp); free(f); free(wt); free(rec);
        return false;
    }
    comp[0] = 1;
    for (i = 3; i * i <= L; i += 2)
        if (!comp[i])
            for (j = i * i; j <= L; j += 2 * i) comp[j] = 1;
    /* f[i] = 1 iff 2i+1 is an odd prime or 1 */
    for (i = 0; i < (size_t)N; i++) {
        size_t v = 2 * i + 1;
        f[i] = (v == 1 || !comp[v]) ? 1u : 0u;
    }
    A154891_ntt(f, sz, wt, 0);
    for (i = 0; i < sz; i++) f[i] = (uint32_t)((uint64_t)f[i] * f[i] % A154891_MOD);
    A154891_ntt(f, sz, wt, 1);

    size_t rc = 0;
    int64_t best = -1;
    for (uint64_t m = 1; m <= N; m++) {
        /* ordered pairs (p,q) odd "primes", p+q = 2m: conv[m-1] */
        int64_t c = (int64_t)f[m - 1];
        if (m & 1) {
            if (m == 1 || !comp[m]) c -= 1; /* p = q = m */
        }
        c /= 2;
        /* 2 + q = 2m with q != 2 prime is impossible (q even) */
        if (c > best) { best = c; rec[rc++] = m; }
    }
    free(comp); free(f); free(wt);
    free(A154891_rec);
    A154891_rec = rec;
    A154891_rec_cnt = rc;
    return true;
}

seq_t a(idx_t n)
{
    static uint64_t N = 0;
    if (n == 0) return 0;
    while (A154891_rec_cnt < (size_t)n) {
        uint64_t nn = N ? N * 2 : ((uint64_t)1 << 15);
        if (nn > ((uint64_t)1 << 24)) break;
        if (!A154891_build(nn)) break;
        N = nn;
    }
    if ((size_t)n > A154891_rec_cnt) return 0;
    return (seq_t)A154891_rec[n - 1];
}
