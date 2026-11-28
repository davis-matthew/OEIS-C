/*
 * A121837  Least positive j such that Product_{k=1..n} D(k) + j is prime,
 *          where D() are the doublets, A020338.
 * https://oeis.org/A121837
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A013632(A121826(n)) -- search: least j >= 1 such that
 *            Product_{k=1..n} D(k) + j is prime, using a multi-precision
 *            product, a small-prime sieve over j, and Montgomery Miller-Rabin
 * Range:     u8 n <= 19, u16 n <= 200, u32 n <= 200, u64 n <= 200,
 *            u128 n <= 200, big any n
 * Validated: full, pass, 200 terms through n = 200 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/is_prime_u64.h"

typedef unsigned __int128 A121837_u128;
#define A121837_BOUND (1u << 20)
#define A121837_WIN 16384

static uint32_t *A121837_pr = NULL;
static size_t A121837_npr = 0;

static void A121837_init_primes(void)
{
    if (A121837_pr) return;
    uint32_t B = A121837_BOUND;
    unsigned char *c = (unsigned char *)calloc((size_t)B + 1, 1);
    size_t cnt = 0;
    for (uint32_t i = 2; i <= B; i++) {
        if (!c[i]) {
            cnt++;
            for (uint64_t j = (uint64_t)i * i; j <= B; j += i) c[j] = 1;
        }
    }
    uint32_t *pr = (uint32_t *)malloc(cnt * sizeof(uint32_t));
    size_t k = 0;
    for (uint32_t i = 2; i <= B; i++) if (!c[i]) pr[k++] = i;
    free(c);
    A121837_npr = cnt;
    A121837_pr = pr;
}

static bool A121837_geq(const uint64_t *x, const uint64_t *y, int L)
{
    for (int j = L - 1; j >= 0; j--)
        if (x[j] != y[j]) return x[j] > y[j];
    return true;
}

static void A121837_sub(uint64_t *x, const uint64_t *y, int L)
{
    uint64_t br = 0;
    for (int j = 0; j < L; j++) {
        uint64_t xj = x[j], yj = y[j];
        uint64_t d = xj - yj - br;
        br = (xj < yj) || (xj == yj && br) ? 1 : 0;
        x[j] = d;
    }
}

/* r = a*b*R^-1 mod N (CIOS); t has L+2 limbs; r may alias a or b */
static void A121837_mont_mul(uint64_t *r, const uint64_t *a, const uint64_t *b,
                             const uint64_t *N, uint64_t ninv, int L, uint64_t *t)
{
    memset(t, 0, (size_t)(L + 2) * sizeof(uint64_t));
    for (int i = 0; i < L; i++) {
        uint64_t bi = b[i], c = 0;
        A121837_u128 s;
        for (int j = 0; j < L; j++) {
            s = (A121837_u128)a[j] * bi + t[j] + c;
            t[j] = (uint64_t)s;
            c = (uint64_t)(s >> 64);
        }
        s = (A121837_u128)t[L] + c;
        t[L] = (uint64_t)s;
        t[L + 1] = (uint64_t)(s >> 64);
        uint64_t m = t[0] * ninv;
        s = (A121837_u128)m * N[0] + t[0];
        c = (uint64_t)(s >> 64);
        for (int j = 1; j < L; j++) {
            s = (A121837_u128)m * N[j] + t[j] + c;
            t[j - 1] = (uint64_t)s;
            c = (uint64_t)(s >> 64);
        }
        s = (A121837_u128)t[L] + c;
        t[L - 1] = (uint64_t)s;
        c = (uint64_t)(s >> 64);
        t[L] = t[L + 1] + c;
    }
    if (t[L] || A121837_geq(t, N, L)) A121837_sub(t, N, L);
    memcpy(r, t, (size_t)L * sizeof(uint64_t));
}

/* Miller-Rabin for odd N >= 2^64 (L limbs, top limb nonzero) */
static bool A121837_mr(const uint64_t *N, int L, const uint64_t *bases, int nb)
{
    uint64_t *buf = (uint64_t *)malloc((size_t)(7 * L + 2) * sizeof(uint64_t));
    uint64_t *R2 = buf, *one = buf + L, *neg = buf + 2 * L, *x = buf + 3 * L,
             *bm = buf + 4 * L, *v = buf + 5 * L, *t = buf + 6 * L;
    uint64_t inv = N[0];
    for (int i = 0; i < 6; i++) inv *= 2 - N[0] * inv;
    uint64_t ninv = (uint64_t)0 - inv;

    /* R^2 mod N by doubling */
    memset(R2, 0, (size_t)L * sizeof(uint64_t));
    R2[0] = 1;
    for (long i = 0; i < 128L * L; i++) {
        uint64_t carry = R2[L - 1] >> 63;
        for (int j = L - 1; j > 0; j--) R2[j] = (R2[j] << 1) | (R2[j - 1] >> 63);
        R2[0] <<= 1;
        if (carry || A121837_geq(R2, N, L)) A121837_sub(R2, N, L);
    }
    memset(v, 0, (size_t)L * sizeof(uint64_t));
    v[0] = 1;
    A121837_mont_mul(one, R2, v, N, ninv, L, t);
    memcpy(neg, N, (size_t)L * sizeof(uint64_t));
    A121837_sub(neg, one, L);

    /* N-1 = N with bit 0 cleared (N odd, no borrow) */
    int s = 0;
    {
        int bit = 1;
        while (!((N[bit / 64] >> (bit % 64)) & 1)) bit++;
        s = bit;
    }
    int top = 64 * L - 1;
    while (!((N[top / 64] >> (top % 64)) & 1)) top--;

    bool result = true;
    for (int bi = 0; bi < nb && result; bi++) {
        memset(v, 0, (size_t)L * sizeof(uint64_t));
        v[0] = bases[bi];
        A121837_mont_mul(bm, R2, v, N, ninv, L, t);
        memcpy(x, one, (size_t)L * sizeof(uint64_t));
        for (int b = top; b >= s; b--) {
            A121837_mont_mul(x, x, x, N, ninv, L, t);
            uint64_t bitv = (b == 0) ? 0 : ((N[b / 64] >> (b % 64)) & 1);
            if (bitv) A121837_mont_mul(x, x, bm, N, ninv, L, t);
        }
        if (memcmp(x, one, (size_t)L * sizeof(uint64_t)) == 0 ||
            memcmp(x, neg, (size_t)L * sizeof(uint64_t)) == 0)
            continue;
        bool ok = false;
        for (int r = 1; r < s; r++) {
            A121837_mont_mul(x, x, x, N, ninv, L, t);
            if (memcmp(x, neg, (size_t)L * sizeof(uint64_t)) == 0) { ok = true; break; }
        }
        if (!ok) result = false;
    }
    free(buf);
    return result;
}

seq_t a(idx_t n)
{
    int cap = 8, L = 1;
    uint64_t *P = (uint64_t *)malloc((size_t)cap * sizeof(uint64_t));
    P[0] = 1;
    for (idx_t k = 1; k <= n; ++k) {
        uint64_t p10 = 10;
        idx_t tt = k;
        while (tt >= 10) { tt /= 10; p10 *= 10; }
        uint64_t dk = (uint64_t)k * (p10 + 1);
        uint64_t c = 0;
        for (int j = 0; j < L; j++) {
            A121837_u128 s = (A121837_u128)P[j] * dk + c;
            P[j] = (uint64_t)s;
            c = (uint64_t)(s >> 64);
        }
        if (c) {
            if (L == cap) {
                cap *= 2;
                P = (uint64_t *)realloc(P, (size_t)cap * sizeof(uint64_t));
            }
            P[L++] = c;
        }
    }

    if (L == 1 && P[0] < ((uint64_t)1 << 62)) {
        uint64_t prod = P[0], j = 1;
        free(P);
        while (!is_prime_u64(prod + j)) j++;
        return (seq_t)j;
    }

    A121837_init_primes();
    size_t np = A121837_npr;
    uint32_t *res = (uint32_t *)malloc(np * sizeof(uint32_t));
    for (size_t i = 0; i < np; i++) {
        uint64_t p = A121837_pr[i], r = 0;
        for (int j = L - 1; j >= 0; j--) {
            r = ((r << 32) | (P[j] >> 32)) % p;
            r = ((r << 32) | (P[j] & 0xffffffffu)) % p;
        }
        res[i] = (uint32_t)r;
    }

    unsigned char *mark = (unsigned char *)malloc(A121837_WIN);
    uint64_t *N = (uint64_t *)malloc((size_t)(L + 1) * sizeof(uint64_t));
    static const uint64_t first[1] = {2};
    static const uint64_t more[6] = {3, 5, 7, 11, 13, 17};
    uint64_t J0 = 1, answer = 0;
    while (!answer) {
        memset(mark, 0, A121837_WIN);
        for (size_t i = 0; i < np; i++) {
            uint64_t p = A121837_pr[i];
            uint64_t off = (p - ((uint64_t)res[i] + J0 % p) % p) % p;
            for (uint64_t o = off; o < A121837_WIN; o += p) mark[o] = 1;
        }
        for (uint64_t i = 0; i < A121837_WIN; i++) {
            if (mark[i]) continue;
            uint64_t j = J0 + i;
            uint64_t c = j;
            for (int q = 0; q < L; q++) {
                uint64_t s = P[q] + c;
                c = (s < c) ? 1 : 0;
                N[q] = s;
            }
            int Ln = L;
            if (c) N[Ln++] = c;
            if (!(N[0] & 1)) continue;
            if (A121837_mr(N, Ln, first, 1) && A121837_mr(N, Ln, more, 6)) {
                answer = j;
                break;
            }
        }
        J0 += A121837_WIN;
    }
    free(N);
    free(mark);
    free(res);
    free(P);
    return (seq_t)answer;
}
