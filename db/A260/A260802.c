/*
 * A260802  Odd numbers x = 2n - 1 such that the concatenation of A019519(n)
 *          and A038395(n-1) is prime.
 * https://oeis.org/A260802
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more, base
 * Formula:   search over odd x = 2n-1 >= 3: build N = concat(1,3,5,...,x)
 *            followed by concat(x-2,...,3,1) as a multi-precision integer,
 *            keep x when N is (probable) prime: trial division by small
 *            primes, then Miller-Rabin with Montgomery arithmetic
 *            (independent of seq_t, which only holds the result x)
 * Range:     u8 n <= 5, u16 n <= 5, u32 n <= 5, u64 n <= 5, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 5 terms through n = 5 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    uint32_t *d;
    int len;
    int cap;
} A260802_num;

static void A260802_reserve(A260802_num *x, int need)
{
    if (need > x->cap) {
        int nc = x->cap ? x->cap : 16;
        while (nc < need) nc *= 2;
        x->d = (uint32_t *)realloc(x->d, (size_t)nc * sizeof(uint32_t));
        x->cap = nc;
    }
}

/* x = x * mult + add */
static void A260802_muladd(A260802_num *x, uint32_t mult, uint32_t add)
{
    uint64_t carry = add;
    int i;
    for (i = 0; i < x->len; i++) {
        uint64_t s = (uint64_t)x->d[i] * mult + carry;
        x->d[i] = (uint32_t)s;
        carry = s >> 32;
    }
    if (carry) {
        A260802_reserve(x, x->len + 1);
        x->d[x->len++] = (uint32_t)carry;
    }
}

static uint32_t A260802_pow10len(uint32_t k)
{
    uint32_t m = 10;
    while (k >= 10) { m *= 10; k /= 10; }
    return m;
}

static void A260802_build(A260802_num *x, uint32_t odd)
{
    uint32_t k;
    x->len = 0;
    A260802_reserve(x, 1);
    for (k = 1; k <= odd; k += 2) {
        if (x->len == 0) { x->d[0] = k; x->len = 1; }
        else A260802_muladd(x, A260802_pow10len(k), k);
    }
    for (k = odd; k >= 3; ) {
        k -= 2;
        A260802_muladd(x, A260802_pow10len(k), k);
    }
}

static bool A260802_ge(const uint32_t *a, const uint32_t *m, int L)
{
    int i;
    for (i = L - 1; i >= 0; i--) {
        if (a[i] != m[i]) return a[i] > m[i];
    }
    return true;
}

static void A260802_sub(uint32_t *a, const uint32_t *m, int L)
{
    uint64_t borrow = 0;
    int i;
    for (i = 0; i < L; i++) {
        uint64_t s = (uint64_t)a[i] - m[i] - borrow;
        a[i] = (uint32_t)s;
        borrow = (s >> 63) & 1;
    }
}

/* r = a*b*R^-1 mod m ; t has L+2 words */
static void A260802_montmul(uint32_t *r, const uint32_t *a, const uint32_t *b,
                            const uint32_t *m, uint32_t minv, int L, uint32_t *t)
{
    int i, j;
    for (i = 0; i < L + 2; i++) t[i] = 0;
    for (i = 0; i < L; i++) {
        uint64_t c = 0, s;
        uint32_t u;
        for (j = 0; j < L; j++) {
            s = (uint64_t)t[j] + (uint64_t)a[j] * b[i] + c;
            t[j] = (uint32_t)s;
            c = s >> 32;
        }
        s = (uint64_t)t[L] + c;
        t[L] = (uint32_t)s;
        t[L + 1] = (uint32_t)(s >> 32);
        u = t[0] * minv;
        s = (uint64_t)t[0] + (uint64_t)u * m[0];
        c = s >> 32;
        for (j = 1; j < L; j++) {
            s = (uint64_t)t[j] + (uint64_t)u * m[j] + c;
            t[j - 1] = (uint32_t)s;
            c = s >> 32;
        }
        s = (uint64_t)t[L] + c;
        t[L - 1] = (uint32_t)s;
        c = s >> 32;
        t[L] = t[L + 1] + (uint32_t)c;
    }
    if (t[L] != 0 || A260802_ge(t, m, L)) A260802_sub(t, m, L);
    for (i = 0; i < L; i++) r[i] = t[i];
}

/* x = v * R mod m (v < m) */
static void A260802_tomont(uint32_t *x, uint32_t v, const uint32_t *m, int L)
{
    int i, j;
    for (i = 0; i < L; i++) x[i] = 0;
    x[0] = v;
    for (i = 0; i < 32 * L; i++) {
        uint32_t top = x[L - 1] >> 31;
        for (j = L - 1; j > 0; j--) x[j] = (x[j] << 1) | (x[j - 1] >> 31);
        x[0] <<= 1;
        if (top || A260802_ge(x, m, L)) A260802_sub(x, m, L);
    }
}

static bool A260802_eq(const uint32_t *a, const uint32_t *b, int L)
{
    int i;
    for (i = 0; i < L; i++) if (a[i] != b[i]) return false;
    return true;
}

/* Miller-Rabin strong probable-prime tests on odd N > 10^6 */
static bool A260802_mr(const uint32_t *N, int L)
{
    static const uint32_t bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    uint32_t *d = (uint32_t *)malloc((size_t)L * sizeof(uint32_t));
    uint32_t *one = (uint32_t *)malloc((size_t)L * sizeof(uint32_t));
    uint32_t *mone = (uint32_t *)malloc((size_t)L * sizeof(uint32_t));
    uint32_t *bm = (uint32_t *)malloc((size_t)L * sizeof(uint32_t));
    uint32_t *y = (uint32_t *)malloc((size_t)L * sizeof(uint32_t));
    uint32_t *t = (uint32_t *)malloc((size_t)(L + 2) * sizeof(uint32_t));
    uint32_t inv = N[0], minv;
    int s = 0, i, j, k, topbit;
    bool result = true;

    for (i = 0; i < 5; i++) inv *= 2 - N[0] * inv;
    minv = (uint32_t)0 - inv;

    for (i = 0; i < L; i++) d[i] = N[i];
    d[0] -= 1; /* N odd */
    for (;;) {
        bool any = false;
        for (i = 0; i < L; i++) if (d[i]) { any = true; break; }
        if (!any || (d[0] & 1)) break;
        for (i = 0; i < L - 1; i++) d[i] = (d[i] >> 1) | (d[i + 1] << 31);
        d[L - 1] >>= 1;
        s++;
    }
    topbit = 32 * L - 1;
    while (topbit > 0 && !((d[topbit / 32] >> (topbit % 32)) & 1)) topbit--;

    A260802_tomont(one, 1, N, L);
    for (i = 0; i < L; i++) mone[i] = N[i];
    A260802_sub(mone, one, L);

    for (k = 0; k < (int)(sizeof(bases) / sizeof(bases[0])) && result; k++) {
        bool ok = false;
        A260802_tomont(bm, bases[k], N, L);
        for (i = 0; i < L; i++) y[i] = one[i];
        for (i = topbit; i >= 0; i--) {
            A260802_montmul(y, y, y, N, minv, L, t);
            if ((d[i / 32] >> (i % 32)) & 1)
                A260802_montmul(y, y, bm, N, minv, L, t);
        }
        if (A260802_eq(y, one, L) || A260802_eq(y, mone, L)) ok = true;
        for (j = 1; j < s && !ok; j++) {
            A260802_montmul(y, y, y, N, minv, L, t);
            if (A260802_eq(y, mone, L)) ok = true;
            else if (A260802_eq(y, one, L)) break;
        }
        if (!ok) result = false;
    }
    free(d); free(one); free(mone); free(bm); free(y); free(t);
    return result;
}

static bool A260802_isprime(const A260802_num *x)
{
    int L = x->len, i;
    uint32_t p;
    while (L > 1 && x->d[L - 1] == 0) L--;
    if (L == 1 && x->d[0] < 1000000u) {
        uint32_t v = x->d[0];
        if (v < 2) return false;
        for (p = 2; p * p <= v; p++) if (v % p == 0) return false;
        return true;
    }
    for (p = 2; p < 1000; p++) {
        uint32_t q;
        bool pr = true;
        uint64_t r = 0;
        for (q = 2; q * q <= p; q++) if (p % q == 0) { pr = false; break; }
        if (!pr) continue;
        for (i = L - 1; i >= 0; i--) r = ((r << 32) | x->d[i]) % p;
        if (r == 0) return false;
    }
    return A260802_mr(x->d, L);
}

seq_t a(idx_t n)
{
    static idx_t *terms = NULL;
    static size_t cnt = 0, cap = 0;
    static uint32_t next_x = 3;
    static A260802_num num = {NULL, 0, 0};

    if (n == 0) return 0;
    while (cnt < (size_t)n) {
        uint32_t x = next_x;
        next_x += 2;
        A260802_build(&num, x);
        if (A260802_isprime(&num)) {
            if (cnt == cap) {
                size_t nc = cap ? cap * 2 : 16;
                terms = (idx_t *)realloc(terms, nc * sizeof(idx_t));
                cap = nc;
            }
            terms[cnt++] = (idx_t)x;
        }
    }
    return (seq_t)terms[n - 1];
}
