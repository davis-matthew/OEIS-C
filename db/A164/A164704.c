/*
 * A164704  A006886 mod 9.
 * https://oeis.org/A164704
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A006886(n) mod 9, where A006886 are the Kaprekar numbers.
 *            k is Kaprekar iff k <= 10^m-1 and (10^m-1) | k(k-1) for some m
 *            >= 1, or k = 1. Method: for each m, factor 10^m-1, enumerate CRT
 *            solutions k = 0 mod A, k = 1 mod B for AB = 10^m-1, then sort
 *            and dedupe. Stop once the n-th value is ce...
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   is_prime_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u128.h"

typedef unsigned __int128 u128_k;
typedef __int128 i128_k;

static u128_k kp_mm(u128_k a, u128_k b, u128_k m) {
    u128_k r = 0;
    a %= m;
    while (b) {
        if (b & 1) { r += a; if (r >= m) r -= m; }
        a += a; if (a >= m) a -= m;
        b >>= 1;
    }
    return r;
}

static u128_k kp_gcd(u128_k a, u128_k b) {
    while (b) { u128_k t = a % b; a = b; b = t; }
    return a;
}

static u128_k kp_rho(u128_k n) {
    if ((n & 1) == 0) return 2;
    for (u128_k c = 1;; c++) {
        u128_k x = 2, y = 2, d = 1;
        while (d == 1) {
            x = kp_mm(x, x, n) + c; if (x >= n) x -= n;
            y = kp_mm(y, y, n) + c; if (y >= n) y -= n;
            y = kp_mm(y, y, n) + c; if (y >= n) y -= n;
            d = kp_gcd(x > y ? x - y : y - x, n);
        }
        if (d != n) return d;
    }
}

static u128_k kp_sqrt(u128_k n) {
    u128_k lo = 0, hi = ((u128_k)1) << 64;
    while (lo < hi) {
        u128_k mid = lo + (hi - lo + 1) / 2;
        if (mid != 0 && mid > n / mid) hi = mid - 1; else lo = mid;
    }
    return lo;
}

static void kp_fac(u128_k n, u128_k *pr, int *cnt) {
    if (n == 1) return;
    if (is_prime_u128(n)) { pr[(*cnt)++] = n; return; }
    u128_k s = kp_sqrt(n);
    if (s * s == n) { kp_fac(s, pr, cnt); kp_fac(s, pr, cnt); return; }
    u128_k d = kp_rho(n);
    kp_fac(d, pr, cnt);
    kp_fac(n / d, pr, cnt);
}

static i128_k kp_inv(i128_k a, i128_k m) {
    i128_k g = m, x = 0, y = 1, aa = a;
    while (aa != 0) {
        i128_k q = g / aa;
        i128_k t = g - q * aa; g = aa; aa = t;
        t = x - q * y; x = y; y = t;
    }
    x %= m;
    if (x < 0) x += m;
    return x;
}

static int kp_cmp(const void *a, const void *b) {
    u128_k x = *(const u128_k *)a, y = *(const u128_k *)b;
    return x < y ? -1 : (x > y ? 1 : 0);
}

static u128_k *kp_vals = 0;
static size_t kp_cnt = 0, kp_cap = 0;
static int kp_M = 0;

static void kp_extend(void) {
    int M = ++kp_M;
    u128_k N = 0;
    for (int i = 0; i < M; i++) N = N * 10 + 9;
    u128_k pr[160];
    int cnt = 0;
    u128_k R = N;
    for (u128_k p = 3; p < 300000; p += 2) {
        if (R % p == 0) {
            while (R % p == 0) { R /= p; pr[cnt++] = p; }
        }
    }
    kp_fac(R, pr, &cnt);
    for (int i = 1; i < cnt; i++) {
        u128_k v = pr[i]; int j = i - 1;
        while (j >= 0 && pr[j] > v) { pr[j + 1] = pr[j]; j--; }
        pr[j + 1] = v;
    }
    u128_k pw[64];
    int np = 0;
    for (int i = 0; i < cnt;) {
        u128_k q = 1; int j = i;
        while (j < cnt && pr[j] == pr[i]) { q *= pr[j]; j++; }
        pw[np++] = q;
        i = j;
    }
    size_t total = (size_t)1 << np;
    if (kp_cnt + total > kp_cap) {
        kp_cap = (kp_cnt + total) * 2 + 16;
        kp_vals = (u128_k *)realloc(kp_vals, kp_cap * sizeof(u128_k));
    }
    for (size_t mask = 0; mask < total; mask++) {
        u128_k A = 1;
        for (int i = 0; i < np; i++) if (mask >> i & 1) A *= pw[i];
        u128_k B = N / A;
        u128_k k;
        if (B == 1) k = N;
        else {
            u128_k inv = (u128_k)kp_inv((i128_k)(A % B), (i128_k)B);
            k = kp_mm(A % B, inv, B) == 1 % B ? 0 : 0;
            k = kp_mm(A, inv, N);
        }
        if (k == 0) continue;
        kp_vals[kp_cnt++] = k;
    }
    qsort(kp_vals, kp_cnt, sizeof(u128_k), kp_cmp);
    size_t w = 0;
    for (size_t i = 0; i < kp_cnt; i++)
        if (w == 0 || kp_vals[w - 1] != kp_vals[i]) kp_vals[w++] = kp_vals[i];
    kp_cnt = w;
}

seq_t a(idx_t n) {
    for (;;) {
        if (kp_cnt >= n) {
            u128_k v = kp_vals[n - 1];
            if (kp_M >= 38) break;
            u128_k N1 = 0;
            for (int i = 0; i < kp_M + 1; i++) N1 = N1 * 10 + 9;
            if (v < (u128_k)10000000000000000000ULL && v * (v - 1) < N1) break;
        }
        if (kp_M >= 38) break;
        kp_extend();
    }
    if (n > kp_cnt) return 0;
    return (seq_t)(unsigned)(kp_vals[n - 1] % 9);
}
