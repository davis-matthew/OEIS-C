/*
 * A383545  Record values in A383543.
 * https://oeis.org/A383545
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A383543(A383544(n)). Computed by searching for successive
 *            records of A383543. A new record above r needs k to be a
 *            multiple of every prime p with p^2 <= r+2, so k steps through
 *            multiples of that primorial. Candidates are filtered by residue
 *            tables mod p^2. Each candidate is then checked ex...
 * Range:     u8 n <= 18, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned __int128 A383545_u128;

#define A383545_PLIM 2000000u
#define A383545_TABMAX 251u

static uint32_t *A383545_pr = NULL;
static uint32_t *A383545_ip = NULL;
static size_t A383545_np = 0;

static void A383545_init_primes(void)
{
    if (A383545_pr) return;
    unsigned char *comp = (unsigned char *)calloc(A383545_PLIM + 1, 1);
    size_t cap = 160000;
    A383545_pr = (uint32_t *)malloc(cap * sizeof(uint32_t));
    for (uint32_t i = 2; i <= A383545_PLIM; ++i) {
        if (!comp[i]) {
            if (A383545_np == cap) {
                cap *= 2;
                A383545_pr = (uint32_t *)realloc(A383545_pr, cap * sizeof(uint32_t));
            }
            A383545_pr[A383545_np++] = i;
            if ((uint64_t)i * i <= A383545_PLIM)
                for (uint32_t j = i * i; j <= A383545_PLIM; j += i) comp[j] = 1;
        }
    }
    free(comp);
    A383545_ip = (uint32_t *)malloc((A383545_np + 1) * sizeof(uint32_t));
}

static uint64_t A383545_isqrt64(uint64_t x)
{
    uint64_t r = 0, bit = (uint64_t)1 << 62;
    while (bit > x) bit >>= 2;
    while (bit) {
        if (x >= r + bit) { x -= r + bit; r = (r >> 1) + bit; }
        else r >>= 1;
        bit >>= 2;
    }
    return r;
}

static A383545_u128 A383545_isqrt128(A383545_u128 x)
{
    if (x < 2) return x;
    int b = 0;
    A383545_u128 t = x;
    while (t) { t >>= 1; b++; }
    A383545_u128 r = (A383545_u128)1 << ((b + 1) / 2);
    for (;;) {
        A383545_u128 y = (r + x / r) >> 1;
        if (y >= r) break;
        r = y;
    }
    return r;
}

/* inverse of a modulo m, gcd(a,m)=1, m < 2^62 */
static int64_t A383545_inv(int64_t a, int64_t m)
{
    int64_t old_r = a, r = m, old_s = 1, s = 0;
    while (r != 0) {
        int64_t q = old_r / r, t;
        t = old_r - q * r; old_r = r; r = t;
        t = old_s - q * s; old_s = s; s = t;
    }
    old_s %= m;
    if (old_s < 0) old_s += m;
    return old_s;
}

/* true iff A383543(k) > r; stores A383543(k) in *fout */
static bool A383545_check(A383545_u128 k, uint64_t r, uint64_t *fout)
{
    uint64_t m = UINT64_MAX;
    bool broke = false;
    for (size_t j = 0; j < A383545_np; ++j) {
        uint64_t p = A383545_pr[j];
        uint64_t M = p * p;
        if (m != UINT64_MAX && (A383545_u128)(M - 1) >= (A383545_u128)m * k) {
            broke = true;
            break;
        }
        if (k % p == 0) { A383545_ip[j] = 0; continue; }
        uint64_t aa = (uint64_t)(k % M);
        uint64_t iv = (uint64_t)A383545_inv((int64_t)aa, (int64_t)M);
        uint64_t i0 = M - iv;
        if (i0 <= r + 1) return false;
        if (i0 < m) m = i0;
        A383545_ip[j] = (uint32_t)(i0 % p);
    }
    uint64_t f = m - 1;
    if (!broke) {
        A383545_u128 *c = (A383545_u128 *)malloc((size_t)(m + 1) * sizeof(A383545_u128));
        for (uint64_t i = 1; i < m; ++i) c[i] = (A383545_u128)i * k + 1;
        for (size_t j = 0; j < A383545_np; ++j) {
            uint64_t s = A383545_ip[j];
            if (!s) continue;
            uint64_t p = A383545_pr[j];
            for (uint64_t i = s; i < m; i += p) c[i] /= p;
        }
        for (uint64_t i = 1; i < m; ++i) {
            A383545_u128 x = c[i];
            if (x > 1) {
                A383545_u128 s = A383545_isqrt128(x);
                if (s * s == x) {
                    if (i <= r + 1) { free(c); return false; }
                    f = i - 1;
                    break;
                }
            }
        }
        free(c);
    }
    *fout = f;
    return true;
}

static unsigned char *A383545_tab = NULL;
static uint64_t A383545_tmod[64];
static size_t A383545_toff[64];
static size_t A383545_nt = 0;

static void A383545_build_tables(uint64_t r)
{
    size_t total = 0;
    A383545_nt = 0;
    for (size_t j = 0; j < A383545_np && A383545_pr[j] <= A383545_TABMAX; ++j) {
        uint64_t p = A383545_pr[j], M = p * p;
        if (M <= r + 2) continue;
        A383545_tmod[A383545_nt] = M;
        A383545_toff[A383545_nt] = total;
        total += (size_t)M;
        A383545_nt++;
    }
    free(A383545_tab);
    A383545_tab = (unsigned char *)calloc(total + 1, 1);
    for (size_t t = 0; t < A383545_nt; ++t) {
        uint64_t M = A383545_tmod[t];
        uint64_t p = A383545_isqrt64(M);
        unsigned char *b = A383545_tab + A383545_toff[t];
        for (uint64_t i = 1; i <= r + 1; ++i) {
            if (i % p == 0) continue;
            uint64_t iv = (uint64_t)A383545_inv((int64_t)(i % M), (int64_t)M);
            b[(M - iv) % M] = 1;
        }
    }
}

seq_t a(idx_t n)
{
    static A383545_u128 recs[256];
    static uint64_t vals[256];
    static uint64_t cnt = 0;
    static uint64_t lastr = 0;
    A383545_init_primes();
    if (cnt == 0) {
        uint64_t f = 0;
        A383545_check(1, 0, &f);
        recs[0] = 1;
        vals[0] = f;
        lastr = f;
        cnt = 1;
    }
    while (cnt < n && cnt < 256) {
        A383545_u128 P = 1;
        for (size_t j = 0; j < A383545_np; ++j) {
            uint64_t p = A383545_pr[j];
            if (p * p <= lastr + 2) P *= p;
            else break;
        }
        A383545_build_tables(lastr);
        A383545_u128 k = (recs[cnt - 1] / P + 1) * P;
        uint64_t res[64], stp[64];
        for (size_t t = 0; t < A383545_nt; ++t) {
            res[t] = (uint64_t)(k % A383545_tmod[t]);
            stp[t] = (uint64_t)(P % A383545_tmod[t]);
        }
        for (;;) {
            bool pass = true;
            for (size_t t = 0; t < A383545_nt; ++t) {
                if (A383545_tab[A383545_toff[t] + (size_t)res[t]]) {
                    pass = false;
                    break;
                }
            }
            if (pass) {
                uint64_t f;
                if (A383545_check(k, lastr, &f)) {
                    lastr = f;
                    recs[cnt] = k;
                    vals[cnt] = f;
                    cnt++;
                    break;
                }
            }
            k += P;
            for (size_t t = 0; t < A383545_nt; ++t) {
                uint64_t v = res[t] + stp[t];
                if (v >= A383545_tmod[t]) v -= A383545_tmod[t];
                res[t] = v;
            }
        }
    }
    return (seq_t)vals[n - 1];
}
