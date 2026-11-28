/*
 * A138790  Numbers k such that A138793(k) is prime.
 * https://oeis.org/A138790
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, bref, hard, more, base
 * Formula:   search -- a(n) = n-th k such that A138793(k) = concat_{j=k..1}
 *            rev(j) is a (probable) prime; trial-division sieve kept
 *            incrementally mod small primes, then a base-2 Fermat test with
 *            multi-limb Montgomery arithmetic
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 2, u64 n <= 2, u128 n <= 2,
 *            big any n
 * Validated: partial, pass, 2 terms through n = 2 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/is_prime_u64.h"

typedef unsigned __int128 A138790_u128;

#define A138790_PLIM 65536
#define A138790_MAXP 6600
#define A138790_MAXT 64

static int A138790_geq(const uint64_t *x, const uint64_t *N, int n)
{
    for (int i = n - 1; i >= 0; i--) {
        if (x[i] != N[i]) return x[i] > N[i];
    }
    return 1;
}

static void A138790_sub(uint64_t *x, const uint64_t *N, int n)
{
    uint64_t br = 0;
    for (int i = 0; i < n; i++) {
        uint64_t a = x[i], b = N[i];
        uint64_t d = a - b - br;
        br = (a < b) || (a == b && br) ? 1 : 0;
        x[i] = d;
    }
}

/* x = 2x mod N, x < N */
static void A138790_dbl(uint64_t *x, const uint64_t *N, int n)
{
    uint64_t carry = 0;
    for (int i = 0; i < n; i++) {
        uint64_t v = x[i];
        x[i] = (v << 1) | carry;
        carry = v >> 63;
    }
    if (carry || A138790_geq(x, N, n)) A138790_sub(x, N, n);
}

/* r = x*x*R^{-1} mod N (Montgomery), x < N; T has 2n limbs of scratch */
static void A138790_msqr(uint64_t *r, const uint64_t *x, const uint64_t *N,
                         uint64_t np, int n, uint64_t *T)
{
    int i, j;
    memset(T, 0, sizeof(uint64_t) * 2 * (size_t)n);
    for (i = 0; i < n; i++) {
        uint64_t c = 0, xi = x[i];
        for (j = i + 1; j < n; j++) {
            A138790_u128 t = (A138790_u128)xi * x[j] + T[i + j] + c;
            T[i + j] = (uint64_t)t;
            c = (uint64_t)(t >> 64);
        }
        T[i + n] = c;
    }
    {
        uint64_t carry = 0;
        for (i = 0; i < 2 * n; i++) {
            uint64_t v = T[i];
            T[i] = (v << 1) | carry;
            carry = v >> 63;
        }
    }
    {
        uint64_t c = 0;
        for (i = 0; i < n; i++) {
            A138790_u128 sq = (A138790_u128)x[i] * x[i];
            A138790_u128 t = (A138790_u128)T[2 * i] + (uint64_t)sq + c;
            T[2 * i] = (uint64_t)t;
            c = (uint64_t)(t >> 64);
            t = (A138790_u128)T[2 * i + 1] + (uint64_t)(sq >> 64) + c;
            T[2 * i + 1] = (uint64_t)t;
            c = (uint64_t)(t >> 64);
        }
    }
    {
        uint64_t top = 0;
        for (i = 0; i < n; i++) {
            uint64_t m = T[i] * np, c = 0;
            for (j = 0; j < n; j++) {
                A138790_u128 t = (A138790_u128)m * N[j] + T[i + j] + c;
                T[i + j] = (uint64_t)t;
                c = (uint64_t)(t >> 64);
            }
            A138790_u128 t = (A138790_u128)T[i + n] + c + top;
            T[i + n] = (uint64_t)t;
            top = (uint64_t)(t >> 64);
        }
        if (top || A138790_geq(T + n, N, n)) A138790_sub(T + n, N, n);
    }
    memcpy(r, T + n, sizeof(uint64_t) * (size_t)n);
}

/* base-2 Fermat probable-prime test of odd N (n limbs, N[n-1] != 0) */
static bool A138790_fermat(const uint64_t *N, int n)
{
    uint64_t inv = N[0];
    for (int i = 0; i < 6; i++) inv *= 2 - N[0] * inv;
    uint64_t np = (uint64_t)0 - inv;

    uint64_t *one = (uint64_t *)calloc((size_t)n, sizeof(uint64_t));
    uint64_t *acc = (uint64_t *)calloc((size_t)n, sizeof(uint64_t));
    uint64_t *T = (uint64_t *)calloc(2 * (size_t)n, sizeof(uint64_t));
    one[0] = 1;
    for (long b = 0; b < 64L * n; b++) A138790_dbl(one, N, n);
    memcpy(acc, one, sizeof(uint64_t) * (size_t)n);

    int hb = 63;
    while (((N[n - 1] >> hb) & 1) == 0) hb--;
    long top = 64L * (n - 1) + hb;
    for (long b = top; b >= 0; b--) {
        A138790_msqr(acc, acc, N, np, n, T);
        int bit = (b == 0) ? 0 : (int)((N[b / 64] >> (b % 64)) & 1);
        if (bit) A138790_dbl(acc, N, n);
    }
    bool ok = memcmp(acc, one, sizeof(uint64_t) * (size_t)n) == 0;
    free(one);
    free(acc);
    free(T);
    return ok;
}

/* builds A138793(k) (D decimal digits) as limbs and tests it */
static bool A138790_bigtest(idx_t k, uint64_t D)
{
    char *dg = (char *)malloc((size_t)D + 1);
    uint64_t pos = 0;
    for (idx_t j = k; j > 0; --j) {
        idx_t t = j;
        while (t > 0) { dg[pos++] = (char)(t % 10); t /= 10; }
    }
    int cap = (int)((D * 34 / 10) / 64 + 3);
    uint64_t *x = (uint64_t *)calloc((size_t)cap, sizeof(uint64_t));
    int used = 0;
    uint64_t i = 0;
    uint64_t first = D % 19;
    if (first == 0) first = 19;
    while (i < D) {
        uint64_t clen = (i == 0) ? first : 19;
        uint64_t chunk = 0, mul = 1;
        for (uint64_t q = 0; q < clen; q++) {
            chunk = chunk * 10 + (uint64_t)dg[i + q];
            mul *= 10;
        }
        i += clen;
        uint64_t c = chunk;
        for (int l = 0; l < used; l++) {
            A138790_u128 t = (A138790_u128)x[l] * mul + c;
            x[l] = (uint64_t)t;
            c = (uint64_t)(t >> 64);
        }
        if (c) x[used++] = c;
    }
    free(dg);
    while (used > 0 && x[used - 1] == 0) used--;
    bool r = false;
    if (used > 0 && (x[0] & 1)) r = A138790_fermat(x, used);
    free(x);
    return r;
}

seq_t a(idx_t n)
{
    static uint32_t primes[A138790_MAXP];
    static uint32_t res[A138790_MAXP];
    static uint32_t pw[A138790_MAXP];
    static uint32_t m10[A138790_MAXP];
    static int np = 0;
    static int curlen = 0;
    static bool inited = false;
    static idx_t next_k = 1;
    static uint64_t D = 0;
    static uint64_t smallN = 0;
    static idx_t found[A138790_MAXT];
    static idx_t cnt = 0;

    if (!inited) {
        for (uint32_t x = 3; x < A138790_PLIM; x += 2) {
            if (x == 5) continue;
            bool ok = true;
            for (uint32_t d = 3; d * d <= x; d += 2)
                if (x % d == 0) { ok = false; break; }
            if (ok && np < A138790_MAXP) primes[np++] = x;
        }
        for (int i = 0; i < np; i++) { res[i] = 0; pw[i] = 1 % primes[i]; }
        inited = true;
    }

    while (cnt < n && cnt < A138790_MAXT) {
        idx_t k = next_k++;
        uint64_t rv = 0;
        int len = 0;
        {
            idx_t t = k;
            while (t > 0) { rv = rv * 10 + (uint64_t)(t % 10); t /= 10; len++; }
        }
        if (len != curlen) {
            for (int i = 0; i < np; i++) {
                uint32_t p = primes[i], q = 1 % p;
                for (int j = 0; j < len; j++) q = (q * 10) % p;
                m10[i] = q;
            }
            curlen = len;
        }
        bool cand = true;
        for (int i = 0; i < np; i++) {
            uint32_t p = primes[i];
            uint32_t r = (uint32_t)(rv % p);
            uint32_t v = (r * pw[i] + res[i]) % p;
            res[i] = v;
            pw[i] = (pw[i] * m10[i]) % p;
            if (v == 0) cand = false;
        }
        if (k <= 9) {
            uint64_t p10 = 1;
            for (uint64_t q = 0; q < D; q++) p10 *= 10;
            smallN = rv * p10 + smallN;
            D += (uint64_t)len;
            if (is_prime_u64(smallN)) found[cnt++] = k;
            continue;
        }
        D += (uint64_t)len;
        if (cand && A138790_bigtest(k, D)) found[cnt++] = k;
    }
    return (seq_t)found[n - 1];
}
