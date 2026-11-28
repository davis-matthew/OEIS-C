/*
 * A103786  a(n) is the minimum k that makes primorial
 *          P(n)/A019565(k)+A019565(k) prime, k>=0, n>0.
 * https://oeis.org/A103786
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = smallest k >= 0 such that P(n)/A019565(k) +
 *            A019565(k) is prime, where P(n) = prime(1)*...*prime(n) and
 *            A019565(k) is the product of prime(i+1) over the set bits i of
 *            k. Runs on an internal multi-limb integer with a Miller-Rabin
 *            test, so the result does not depend on the width of s...
 * Range:     u8 n <= 84, u16 n <= 84, u32 n <= 84, u64 n <= 84, u128 n <= 84,
 *            big any n
 * Validated: partial, pass, 84 terms through n = 84 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define A103786_BL 128          /* limbs of 32 bits -> 4096-bit numbers */
#define A103786_MAXM 300        /* max number of primes in the primorial */
#define A103786_NPR 2000

typedef struct { uint32_t w[A103786_BL]; int len; } A103786_bn;

static uint32_t A103786_pr[A103786_NPR];
static int A103786_init = 0;

static void A103786_build_primes(void)
{
    int c = 0;
    uint32_t x = 2;
    while (c < A103786_NPR) {
        bool ok = true;
        for (int i = 0; i < c && A103786_pr[i] * A103786_pr[i] <= x; i++)
            if (x % A103786_pr[i] == 0) { ok = false; break; }
        if (ok) A103786_pr[c++] = x;
        x++;
    }
    A103786_init = 1;
}

static void A103786_mul_small(A103786_bn *a, uint32_t m)
{
    uint64_t c = 0;
    for (int i = 0; i < a->len; i++) {
        c += (uint64_t)a->w[i] * m;
        a->w[i] = (uint32_t)c;
        c >>= 32;
    }
    if (c) a->w[a->len++] = (uint32_t)c;
}

static void A103786_add(const A103786_bn *a, const A103786_bn *b, A103786_bn *r)
{
    int L = a->len > b->len ? a->len : b->len;
    uint64_t c = 0;
    for (int i = 0; i < L; i++) {
        c += (uint64_t)(i < a->len ? a->w[i] : 0) + (uint64_t)(i < b->len ? b->w[i] : 0);
        r->w[i] = (uint32_t)c;
        c >>= 32;
    }
    if (c) r->w[L++] = (uint32_t)c;
    r->len = L;
}

static uint32_t A103786_mod_small(const A103786_bn *a, uint32_t m)
{
    uint64_t r = 0;
    for (int i = a->len - 1; i >= 0; i--)
        r = ((r << 32) | a->w[i]) % m;
    return (uint32_t)r;
}

static int A103786_cmp(const uint32_t *a, const uint32_t *b, int L)
{
    for (int i = L - 1; i >= 0; i--) {
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    }
    return 0;
}

static void A103786_sub(uint32_t *a, const uint32_t *b, int L)
{
    uint64_t br = 0;
    for (int i = 0; i < L; i++) {
        uint64_t d = (uint64_t)a[i] - b[i] - br;
        a[i] = (uint32_t)d;
        br = (d >> 63) & 1;
    }
}

static void A103786_montmul(const uint32_t *a, const uint32_t *b, const uint32_t *N,
                            int L, uint32_t ninv, uint32_t *out)
{
    uint32_t t[A103786_BL + 2];
    memset(t, 0, sizeof(t));
    for (int i = 0; i < L; i++) {
        uint64_t C = 0;
        for (int j = 0; j < L; j++) {
            C = (uint64_t)t[j] + (uint64_t)a[j] * b[i] + C;
            t[j] = (uint32_t)C;
            C >>= 32;
        }
        C = (uint64_t)t[L] + C;
        t[L] = (uint32_t)C;
        t[L + 1] = (uint32_t)(C >> 32);
        uint32_t m = t[0] * ninv;
        C = ((uint64_t)t[0] + (uint64_t)m * N[0]) >> 32;
        for (int j = 1; j < L; j++) {
            C = (uint64_t)t[j] + (uint64_t)m * N[j] + C;
            t[j - 1] = (uint32_t)C;
            C >>= 32;
        }
        C = (uint64_t)t[L] + C;
        t[L - 1] = (uint32_t)C;
        C >>= 32;
        t[L] = t[L + 1] + (uint32_t)C;
    }
    if (t[L] || A103786_cmp(t, N, L) >= 0) A103786_sub(t, N, L);
    memcpy(out, t, sizeof(uint32_t) * (size_t)L);
}

/* x = 2x mod N, x < N */
static void A103786_dbl(uint32_t *x, const uint32_t *N, int L)
{
    uint32_t carry = 0;
    for (int i = 0; i < L; i++) {
        uint32_t nc = x[i] >> 31;
        x[i] = (x[i] << 1) | carry;
        carry = nc;
    }
    if (carry || A103786_cmp(x, N, L) >= 0) A103786_sub(x, N, L);
}

static uint64_t A103786_mulmod64(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)((unsigned __int128)a * b % m);
}

static bool A103786_mr64(uint64_t n)
{
    static const uint64_t bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    if (n < 2) return false;
    for (int i = 0; i < 12; i++) {
        if (n == bases[i]) return true;
        if (n % bases[i] == 0) return false;
    }
    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 12; i++) {
        uint64_t x = 1, b = bases[i] % n, e = d;
        while (e) {
            if (e & 1) x = A103786_mulmod64(x, b, n);
            b = A103786_mulmod64(b, b, n);
            e >>= 1;
        }
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (int r = 1; r < s; r++) {
            x = A103786_mulmod64(x, x, n);
            if (x == n - 1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

static bool A103786_isprime(const A103786_bn *Nb, int m)
{
    int L = Nb->len;
    while (L > 1 && Nb->w[L - 1] == 0) L--;
    if (L <= 2) {
        uint64_t v = (uint64_t)Nb->w[0] | (L == 2 ? ((uint64_t)Nb->w[1] << 32) : 0);
        return A103786_mr64(v);
    }
    /* trial division by primes beyond the first m (N is coprime to those) */
    for (int i = m; i < m + 300 && i < A103786_NPR; i++)
        if (A103786_mod_small(Nb, A103786_pr[i]) == 0) return false;

    const uint32_t *N = Nb->w;
    uint32_t inv = 1;
    for (int i = 0; i < 5; i++) inv *= 2u - N[0] * inv;
    uint32_t ninv = 0u - inv;

    uint32_t one[A103786_BL], R2[A103786_BL], mone[A103786_BL];
    uint32_t x[A103786_BL], bm[A103786_BL], tmp[A103786_BL], nm1[A103786_BL];
    memset(one, 0, sizeof(one));
    one[0] = 1;
    for (int i = 0; i < 32 * L; i++) A103786_dbl(one, N, L);      /* R mod N */
    memcpy(R2, one, sizeof(uint32_t) * (size_t)L);
    for (int i = 0; i < 32 * L; i++) A103786_dbl(R2, N, L);       /* R^2 mod N */
    memcpy(mone, N, sizeof(uint32_t) * (size_t)L);
    A103786_sub(mone, one, L);                                     /* -R mod N */
    memcpy(nm1, N, sizeof(uint32_t) * (size_t)L);
    nm1[0] -= 1;                                                   /* N odd */

    int s = 0;
    while (((nm1[s / 32] >> (s % 32)) & 1) == 0) s++;
    int top = 32 * L - 1;
    while (((nm1[top / 32] >> (top % 32)) & 1) == 0) top--;

    static const uint32_t bases[10] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29};
    for (int bi = 0; bi < 10; bi++) {
        memset(tmp, 0, sizeof(uint32_t) * (size_t)L);
        tmp[0] = bases[bi];
        A103786_montmul(tmp, R2, N, L, ninv, bm);
        memcpy(x, one, sizeof(uint32_t) * (size_t)L);
        for (int bit = top; bit >= s; bit--) {
            A103786_montmul(x, x, N, L, ninv, x);
            if ((nm1[bit / 32] >> (bit % 32)) & 1)
                A103786_montmul(x, bm, N, L, ninv, x);
        }
        if (A103786_cmp(x, one, L) == 0 || A103786_cmp(x, mone, L) == 0) continue;
        bool ok = false;
        for (int r = 1; r < s; r++) {
            A103786_montmul(x, x, N, L, ninv, x);
            if (A103786_cmp(x, mone, L) == 0) { ok = true; break; }
            if (A103786_cmp(x, one, L) == 0) return false;
        }
        if (!ok) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    if (!A103786_init) A103786_build_primes();
    int m = (n > A103786_MAXM) ? A103786_MAXM : (int)n;
    A103786_bn d, q, v;
    for (idx_t k = 0; ; k++) {
        if (m < 64 && k >= ((idx_t)1 << m)) break;
        d.w[0] = 1; d.len = 1;
        q.w[0] = 1; q.len = 1;
        for (int i = 0; i < m; i++) {
            if (i < 64 && ((k >> i) & 1)) A103786_mul_small(&d, A103786_pr[i]);
            else A103786_mul_small(&q, A103786_pr[i]);
        }
        A103786_add(&q, &d, &v);
        if (A103786_isprime(&v, m)) return (seq_t)k;
    }
    return 0;
}
