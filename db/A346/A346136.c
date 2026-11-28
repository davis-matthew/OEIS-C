/*
 * A346136  a(n) is the number of iterations that n requires to reach 1 under
 *          the map n -> A346063(n).
 * https://oeis.org/A346136
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(1) = 0; for n > 1 start from p = prime(n) and repeat p ->
 *            A039634(p^2-1), the largest prime binary prefix of p^2-1,
 *            counting the steps until p = 2. This equals the A346063
 *            iteration because prime(primepi(q)) = q for every prime q, so
 *            the chain needs no prime counting, only primality tests on pr...
 * Range:     u8 n <= 77, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 77 terms through n = 77 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/is_prime_u64.h"

#define A346136_BL 192   /* max 32-bit limbs */

static uint64_t a346136_nth_prime(uint64_t n)
{
    uint64_t lim = 64;
    for (;;) {
        unsigned char *comp = (unsigned char *)calloc((size_t)lim + 1, 1);
        uint64_t i, j, cnt = 0;
        if (!comp) return 0;
        for (i = 2; i * i <= lim; i++)
            if (!comp[i])
                for (j = i * i; j <= lim; j += i) comp[j] = 1;
        for (i = 2; i <= lim; i++) {
            if (!comp[i]) {
                cnt++;
                if (cnt == n) { free(comp); return i; }
            }
        }
        free(comp);
        lim *= 2;
    }
}

static int a346136_norm(const uint32_t *a, int n)
{
    while (n > 0 && a[n - 1] == 0) n--;
    return n;
}

static int a346136_bits(const uint32_t *a, int n)
{
    uint32_t t;
    int b = 0;
    if (n == 0) return 0;
    t = a[n - 1];
    while (t) { b++; t >>= 1; }
    return (n - 1) * 32 + b;
}

/* r = a >> sh, returns normalized length */
static int a346136_shr(const uint32_t *a, int an, int sh, uint32_t *r)
{
    int limb = sh / 32, bit = sh % 32, rn, i;
    rn = an - limb;
    if (rn <= 0) return 0;
    for (i = 0; i < rn; i++) {
        uint32_t v = a[i + limb] >> bit;
        if (bit && i + limb + 1 < an) v |= a[i + limb + 1] << (32 - bit);
        r[i] = v;
    }
    return a346136_norm(r, rn);
}

static uint32_t a346136_mod_small(const uint32_t *a, int n, uint32_t d)
{
    uint64_t r = 0;
    int i;
    for (i = n - 1; i >= 0; i--) r = ((r << 32) | a[i]) % d;
    return (uint32_t)r;
}

static int a346136_cmp(const uint32_t *a, const uint32_t *b, int k)
{
    int i;
    for (i = k - 1; i >= 0; i--) {
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    }
    return 0;
}

static void a346136_sub(uint32_t *a, const uint32_t *b, int k)
{
    uint64_t br = 0;
    int i;
    for (i = 0; i < k; i++) {
        uint64_t s = (uint64_t)a[i] - b[i] - br;
        a[i] = (uint32_t)s;
        br = (s >> 63) & 1;
    }
}

static void a346136_mont_mul(const uint32_t *a, const uint32_t *b, uint32_t *r,
                             const uint32_t *N, int k, uint32_t ninv)
{
    uint32_t t[A346136_BL + 2];
    int i, j;
    for (i = 0; i < k + 2; i++) t[i] = 0;
    for (i = 0; i < k; i++) {
        uint64_t C = 0, bi = b[i], s;
        uint32_t m;
        for (j = 0; j < k; j++) {
            s = (uint64_t)a[j] * bi + t[j] + C;
            t[j] = (uint32_t)s;
            C = s >> 32;
        }
        s = (uint64_t)t[k] + C;
        t[k] = (uint32_t)s;
        t[k + 1] = (uint32_t)(s >> 32);
        m = t[0] * ninv;
        s = (uint64_t)m * N[0] + t[0];
        C = s >> 32;
        for (j = 1; j < k; j++) {
            s = (uint64_t)m * N[j] + t[j] + C;
            t[j - 1] = (uint32_t)s;
            C = s >> 32;
        }
        s = (uint64_t)t[k] + C;
        t[k - 1] = (uint32_t)s;
        C = s >> 32;
        t[k] = t[k + 1] + (uint32_t)C;
    }
    if (t[k] || a346136_cmp(t, N, k) >= 0) a346136_sub(t, N, k);
    for (i = 0; i < k; i++) r[i] = t[i];
}

/* x = 2x mod N (x < N) */
static void a346136_dbl(uint32_t *x, const uint32_t *N, int k)
{
    uint32_t carry = 0;
    int i;
    for (i = 0; i < k; i++) {
        uint32_t nc = x[i] >> 31;
        x[i] = (x[i] << 1) | carry;
        carry = nc;
    }
    if (carry || a346136_cmp(x, N, k) >= 0) a346136_sub(x, N, k);
}

/* Miller-Rabin for odd N with k limbs, N > 2^64 */
static bool a346136_bn_is_prime(const uint32_t *N, int k)
{
    static const uint32_t bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    uint32_t Rm[A346136_BL], R2[A346136_BL], mone[A346136_BL], d[A346136_BL];
    uint32_t bv[A346136_BL], bM[A346136_BL], x[A346136_BL];
    uint32_t inv, ninv, dd;
    int i, s, top, bi, r;
    if ((N[0] & 1) == 0) return false;
    for (dd = 3; dd < 1000; dd += 2)
        if (a346136_mod_small(N, k, dd) == 0) return false;
    inv = N[0];
    for (i = 0; i < 5; i++) inv *= 2u - N[0] * inv;
    ninv = (uint32_t)(0u - inv);
    for (i = 0; i < k; i++) Rm[i] = 0;
    Rm[0] = 1;
    for (i = 0; i < 32 * k; i++) a346136_dbl(Rm, N, k);
    for (i = 0; i < k; i++) R2[i] = Rm[i];
    for (i = 0; i < 32 * k; i++) a346136_dbl(R2, N, k);
    for (i = 0; i < k; i++) mone[i] = N[i];
    a346136_sub(mone, Rm, k);
    for (i = 0; i < k; i++) d[i] = N[i];
    d[0] -= 1;
    s = 0;
    while (((d[s >> 5] >> (s & 31)) & 1) == 0) s++;
    top = a346136_bits(d, k) - 1;
    for (bi = 0; bi < 12; bi++) {
        bool ok = false;
        for (i = 0; i < k; i++) bv[i] = 0;
        bv[0] = bases[bi];
        a346136_mont_mul(bv, R2, bM, N, k, ninv);
        for (i = 0; i < k; i++) x[i] = bM[i];
        for (i = top - 1; i >= s; i--) {
            a346136_mont_mul(x, x, x, N, k, ninv);
            if ((d[i >> 5] >> (i & 31)) & 1)
                a346136_mont_mul(x, bM, x, N, k, ninv);
        }
        if (a346136_cmp(x, Rm, k) == 0 || a346136_cmp(x, mone, k) == 0) continue;
        for (r = 1; r < s; r++) {
            a346136_mont_mul(x, x, x, N, k, ninv);
            if (a346136_cmp(x, mone, k) == 0) { ok = true; break; }
            if (a346136_cmp(x, Rm, k) == 0) break;
        }
        if (!ok) return false;
    }
    return true;
}

/* q = largest prime binary prefix of m; returns length of q (0 if none) */
static int a346136_prefix_prime(const uint32_t *m, int mn, uint32_t *q)
{
    int L = a346136_bits(m, mn), j, qn;
    for (j = L; j >= 2; j--) {
        qn = a346136_shr(m, mn, L - j, q);
        if (j <= 64) {
            uint64_t v = q[0];
            if (qn > 1) v |= (uint64_t)q[1] << 32;
            if (is_prime_u64(v)) return qn;
        } else {
            if (a346136_bn_is_prime(q, qn)) return qn;
        }
    }
    return 0;
}

seq_t a(idx_t n)
{
    uint32_t p[A346136_BL], m[A346136_BL];
    int pn, mn, i, j;
    uint64_t p0, steps = 0, t;
    seq_t res;
    if (n <= 1) return 0;
    p0 = a346136_nth_prime((uint64_t)n);
    p[0] = (uint32_t)p0;
    p[1] = (uint32_t)(p0 >> 32);
    pn = a346136_norm(p, 2);
    while (!(pn == 1 && p[0] == 2)) {
        if (2 * pn + 1 > A346136_BL) break;
        mn = 2 * pn;
        for (i = 0; i < mn; i++) m[i] = 0;
        for (i = 0; i < pn; i++) {
            uint64_t C = 0;
            for (j = 0; j < pn; j++) {
                uint64_t s = (uint64_t)p[i] * p[j] + m[i + j] + C;
                m[i + j] = (uint32_t)s;
                C = s >> 32;
            }
            m[i + pn] = (uint32_t)C;
        }
        i = 0;
        while (m[i] == 0) { m[i] = 0xFFFFFFFFu; i++; }
        m[i]--;
        mn = a346136_norm(m, mn);
        pn = a346136_prefix_prime(m, mn, p);
        steps++;
        if (pn == 0 || steps > 10000000ULL) break;
    }
    res = 0;
    for (t = 0; t < steps; t++) res++;
    return res;
}
