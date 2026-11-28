/*
 * A307356  a(n) is the numbers of 2's in row n of triangle A307239.
 * https://oeis.org/A307356
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = #{k : T(n,k) = 2}, where T(n,0) = T(n,n) = 1 and T(n,k) =
 *            A007947(T(n-1,k-1) + T(n-1,k)) (triangle A307239). Rows are
 *            built incrementally and cached. Radicals come from a smallest-
 *            prime-factor sieve for small values, and from trial division
 *            followed by Miller-Rabin and Pollard rho for lar...
 * Range:     u8 n <= 277, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8193 terms through n = 8192 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"

#define A307356_LIM (1u << 22)

static uint32_t *A307356_spf = NULL;

static void A307356_build_spf(void) {
    uint32_t i, j;
    A307356_spf = (uint32_t *)calloc(A307356_LIM, sizeof(uint32_t));
    for (i = 2; i < A307356_LIM; i++) {
        if (A307356_spf[i] == 0) {
            for (j = i; j < A307356_LIM; j += i)
                if (A307356_spf[j] == 0) A307356_spf[j] = i;
        }
    }
}

static uint64_t A307356_mulmod(uint64_t a, uint64_t b, uint64_t m) {
    return (uint64_t)(((unsigned __int128)a * b) % m);
}

static uint64_t A307356_powmod(uint64_t b, uint64_t e, uint64_t m) {
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = A307356_mulmod(r, b, m);
        b = A307356_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

static int A307356_isprime(uint64_t n) {
    static const uint64_t bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    uint64_t d;
    int s, i, r;
    if (n < 2) return 0;
    for (i = 0; i < 12; i++) {
        if (n % bases[i] == 0) return n == bases[i];
    }
    d = n - 1;
    s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (i = 0; i < 12; i++) {
        uint64_t x = A307356_powmod(bases[i], d, n);
        if (x == 1 || x == n - 1) continue;
        for (r = 1; r < s; r++) {
            x = A307356_mulmod(x, x, n);
            if (x == n - 1) break;
        }
        if (r == s) return 0;
    }
    return 1;
}

static uint64_t A307356_gcd(uint64_t a, uint64_t b) {
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static uint64_t A307356_f(uint64_t y, uint64_t c, uint64_t n) {
    uint64_t r = A307356_mulmod(y, y, n);
    uint64_t s = r + c;
    if (s < r || s >= n) s -= n;
    return s;
}

static uint64_t A307356_rho(uint64_t n) {
    uint64_t c;
    if (n % 2 == 0) return 2;
    for (c = 1;; c++) {
        uint64_t y = 2, x = 2, ys = 2, q = 1, g = 1, r = 1, k, i;
        const uint64_t m = 128;
        do {
            x = y;
            for (i = 0; i < r; i++) y = A307356_f(y, c, n);
            k = 0;
            do {
                uint64_t lim = (m < r - k) ? m : (r - k);
                ys = y;
                for (i = 0; i < lim; i++) {
                    y = A307356_f(y, c, n);
                    q = A307356_mulmod(q, x > y ? x - y : y - x, n);
                }
                g = A307356_gcd(q, n);
                k += m;
            } while (k < r && g == 1);
            r <<= 1;
        } while (g == 1);
        if (g == n) {
            do {
                ys = A307356_f(ys, c, n);
                g = A307356_gcd(x > ys ? x - ys : ys - x, n);
            } while (g == 1);
        }
        if (g != n) return g;
    }
}

static void A307356_collect(uint64_t m, uint64_t *pr, int *cnt) {
    if (m == 1) return;
    if (m < A307356_LIM) {
        while (m > 1) {
            uint32_t p = A307356_spf[m];
            pr[(*cnt)++] = p;
            while (m % p == 0) m /= p;
        }
        return;
    }
    if (A307356_isprime(m)) { pr[(*cnt)++] = m; return; }
    {
        uint64_t d = A307356_rho(m);
        A307356_collect(d, pr, cnt);
        A307356_collect(m / d, pr, cnt);
    }
}

static uint64_t A307356_rad(uint64_t m) {
    uint64_t res = 1;
    if (m < A307356_LIM) {
        while (m > 1) {
            uint32_t p = A307356_spf[m];
            res *= p;
            while (m % p == 0) m /= p;
        }
        return res;
    }
    {
        uint64_t p;
        uint64_t pr[128];
        int cnt = 0, i, j;
        for (p = 2; p < 1000 && p * p <= m; p++) {
            if (A307356_spf[p] != p) continue;
            if (m % p == 0) {
                res *= p;
                while (m % p == 0) m /= p;
            }
        }
        if (m == 1) return res;
        A307356_collect(m, pr, &cnt);
        for (i = 0; i < cnt; i++) {
            int dup = 0;
            for (j = 0; j < i; j++) if (pr[j] == pr[i]) { dup = 1; break; }
            if (!dup) res *= pr[i];
        }
        return res;
    }
}

static uint64_t *A307356_row = NULL;
static uint64_t *A307356_cnt = NULL;
static idx_t A307356_done = 0;
static idx_t A307356_cap = 0;

seq_t a(idx_t n) {
    if (A307356_spf == NULL) A307356_build_spf();
    if (A307356_row == NULL) {
        A307356_cap = 64;
        A307356_row = (uint64_t *)malloc((size_t)(A307356_cap + 2) * sizeof(uint64_t));
        A307356_cnt = (uint64_t *)malloc((size_t)(A307356_cap + 2) * sizeof(uint64_t));
        A307356_row[0] = 1;
        A307356_cnt[0] = 0;
        A307356_done = 0;
    }
    if (n > A307356_done) {
        idx_t i, j;
        if (n + 2 > A307356_cap) {
            idx_t nc = A307356_cap;
            while (nc < n + 2) nc *= 2;
            A307356_row = (uint64_t *)realloc(A307356_row, (size_t)(nc + 2) * sizeof(uint64_t));
            A307356_cnt = (uint64_t *)realloc(A307356_cnt, (size_t)(nc + 2) * sizeof(uint64_t));
            A307356_cap = nc;
        }
        for (i = A307356_done + 1; i <= n; i++) {
            uint64_t c = 0;
            A307356_row[i] = 0;
            for (j = i; j >= 1; j--) {
                A307356_row[j] = A307356_rad(A307356_row[j - 1] + A307356_row[j]);
            }
            for (j = 0; j <= i; j++) if (A307356_row[j] == 2) c++;
            A307356_cnt[i] = c;
        }
        A307356_done = n;
    }
    return (seq_t)A307356_cnt[n];
}
