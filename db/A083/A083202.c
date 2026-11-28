/*
 * A083202  a(n) = gcd(A000055(n), A000055(n+1)).
 * https://oeis.org/A083202
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(A000055(n), A000055(n+1)), where A000055(m) = r(m) -
 *            Sum_{1<=i<=m/2} r(i)*r(m-i) + [m even]*binomial(r(m/2)+1, 2),
 *            A000055(0) = 1, r = A000081: r(1) = 1, r(m+1) =
 *            (1/m)*Sum_{k=1..m} s(k)*r(m+1-k), s(k) = Sum_{d|k} d*r(d). Both
 *            tree counts are computed exactly as multi-limb integers (th...
 * Range:     u8 n <= 327, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

static size_t A83_len(const uint32_t *x, size_t L)
{
    while (L > 0 && x[L - 1] == 0) L--;
    return L;
}

static void A83_muladd(uint32_t *acc, size_t L, const uint32_t *a, size_t la,
                       const uint32_t *b, size_t lb)
{
    size_t i, j, p;
    for (i = 0; i < la; i++) {
        uint64_t carry = 0;
        if (a[i] == 0) continue;
        for (j = 0; j < lb && i + j < L; j++) {
            uint64_t t = (uint64_t)a[i] * b[j] + acc[i + j] + carry;
            acc[i + j] = (uint32_t)t;
            carry = t >> 32;
        }
        for (p = i + lb; carry && p < L; p++) {
            uint64_t t = (uint64_t)acc[p] + carry;
            acc[p] = (uint32_t)t;
            carry = t >> 32;
        }
    }
}

static void A83_mulsadd(uint32_t *acc, size_t L, const uint32_t *a, size_t la, uint32_t m)
{
    uint64_t carry = 0;
    size_t i;
    for (i = 0; i < la && i < L; i++) {
        uint64_t t = (uint64_t)a[i] * m + acc[i] + carry;
        acc[i] = (uint32_t)t;
        carry = t >> 32;
    }
    for (; carry && i < L; i++) {
        uint64_t t = (uint64_t)acc[i] + carry;
        acc[i] = (uint32_t)t;
        carry = t >> 32;
    }
}

static void A83_add(uint32_t *a, const uint32_t *b, size_t L)
{
    uint64_t c = 0;
    size_t i;
    for (i = 0; i < L; i++) {
        c += (uint64_t)a[i] + b[i];
        a[i] = (uint32_t)c;
        c >>= 32;
    }
}

static void A83_sub(uint32_t *a, const uint32_t *b, size_t L)
{
    uint64_t br = 0;
    size_t i;
    for (i = 0; i < L; i++) {
        uint64_t t = (uint64_t)a[i] - b[i] - br;
        a[i] = (uint32_t)t;
        br = (t >> 63) & 1;
    }
}

static void A83_divs(uint32_t *a, size_t L, uint32_t d)
{
    uint64_t rem = 0;
    size_t i = L;
    while (i > 0) {
        uint64_t cur;
        i--;
        cur = (rem << 32) | a[i];
        a[i] = (uint32_t)(cur / d);
        rem = cur % d;
    }
}

static void A83_shr1(uint32_t *a, size_t L)
{
    size_t i;
    for (i = 0; i < L; i++) {
        uint32_t hi = (i + 1 < L) ? a[i + 1] : 0;
        a[i] = (a[i] >> 1) | (hi << 31);
    }
}

static int A83_cmp(const uint32_t *a, const uint32_t *b, size_t L)
{
    size_t i = L;
    while (i > 0) {
        i--;
        if (a[i] != b[i]) return a[i] > b[i] ? 1 : -1;
    }
    return 0;
}

static int A83_iszero(const uint32_t *a, size_t L)
{
    size_t i;
    for (i = 0; i < L; i++) if (a[i]) return 0;
    return 1;
}

/* number of trees with Nn nodes into out (L limbs) */
static void A83_trees(uint32_t *out, size_t Nn, const uint32_t *r, const size_t *lr,
                      size_t L, uint32_t *buf, uint32_t *buf2)
{
    size_t i;
    memset(out, 0, L * sizeof(uint32_t));
    if (Nn == 0) { out[0] = 1; return; }
    memcpy(out, r + Nn * L, L * sizeof(uint32_t));
    if (Nn % 2 == 0) {
        const uint32_t *h = r + (Nn / 2) * L;
        memset(buf2, 0, L * sizeof(uint32_t));
        memcpy(buf2, h, L * sizeof(uint32_t));
        memset(buf, 0, L * sizeof(uint32_t));
        buf[0] = 1;
        A83_add(buf2, buf, L);
        memset(buf, 0, L * sizeof(uint32_t));
        A83_muladd(buf, L, h, lr[Nn / 2], buf2, A83_len(buf2, L));
        A83_divs(buf, L, 2);
        A83_add(out, buf, L);
    }
    for (i = 1; 2 * i <= Nn; i++) {
        memset(buf, 0, L * sizeof(uint32_t));
        A83_muladd(buf, L, r + i * L, lr[i], r + (Nn - i) * L, lr[Nn - i]);
        A83_sub(out, buf, L);
    }
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n + 1, L = (N * 2) / 32 + 6, m, k, d, sh = 0, i;
    uint32_t *r = (uint32_t *)calloc((N + 2) * L, sizeof(uint32_t));
    uint32_t *s = (uint32_t *)calloc((N + 2) * L, sizeof(uint32_t));
    size_t *lr = (size_t *)calloc(N + 2, sizeof(size_t));
    size_t *ls = (size_t *)calloc(N + 2, sizeof(size_t));
    uint32_t *buf = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *buf2 = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *x = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *y = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *pa, *pb, *tp;
    seq_t res = 0;

    r[L] = 1; s[L] = 1; lr[1] = 1; ls[1] = 1;
    for (m = 1; m < N; m++) {
        uint32_t *R = r + (m + 1) * L, *S = s + (m + 1) * L;
        for (k = 1; k <= m; k++)
            A83_muladd(R, L, s + k * L, ls[k], r + (m + 1 - k) * L, lr[m + 1 - k]);
        A83_divs(R, L, (uint32_t)m);
        lr[m + 1] = A83_len(R, L);
        for (d = 1; d <= m + 1; d++)
            if ((m + 1) % d == 0)
                A83_mulsadd(S, L, r + d * L, lr[d], (uint32_t)d);
        ls[m + 1] = A83_len(S, L);
    }

    A83_trees(x, N - 1, r, lr, L, buf, buf2);
    A83_trees(y, N, r, lr, L, buf, buf2);

    /* binary gcd */
    pa = x; pb = y;
    while (((pa[0] | pb[0]) & 1u) == 0) {
        A83_shr1(pa, L); A83_shr1(pb, L); sh++;
    }
    while ((pa[0] & 1u) == 0) A83_shr1(pa, L);
    while (!A83_iszero(pb, L)) {
        while ((pb[0] & 1u) == 0) A83_shr1(pb, L);
        if (A83_cmp(pa, pb, L) > 0) { tp = pa; pa = pb; pb = tp; }
        A83_sub(pb, pa, L);
    }

    i = L;
    while (i > 0) {
        i--;
        res = (seq_t)(res * 65536u);
        res = (seq_t)(res + (pa[i] >> 16));
        res = (seq_t)(res * 65536u);
        res = (seq_t)(res + (pa[i] & 0xFFFFu));
    }
    for (i = 0; i < sh; i++) res = (seq_t)(res * 2u);

    free(r); free(s); free(lr); free(ls);
    free(buf); free(buf2); free(x); free(y);
    return res;
}
