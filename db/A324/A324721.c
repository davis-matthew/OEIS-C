/*
 * A324721  Positions of positive terms in A323244; numbers n for which
 *          2*A156552(n) > A323243(n).
 * https://oeis.org/A324721
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search over k >= 2 in increasing order: k is a term iff
 *            A156552(k) is deficient, i.e. sigma(A156552(k)) < 2*A156552(k),
 *            where A156552(k) has bits placed according to k's factorization
 *            (the inverse of A005940). The test for large A156552(k) removes
 *            the power of 2 exactly, then uses trial division...
 * Range:     u8 n <= 211, u16 n <= 7676, u32 n <= 7676, u64 n <= 7676,
 *            u128 n <= 7676, big any n
 * Validated: full, pass, 7676 terms through n = 7676 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define A324721_LIM (1u << 21)

static uint32_t *a324721_pr = 0;
static size_t a324721_npr = 0;
static uint64_t *a324721_terms = 0;
static size_t a324721_nterms = 0, a324721_cap = 0;
static uint64_t a324721_nextv = 2;

static void a324721_init(void) {
    if (a324721_pr) return;
    unsigned char *s = (unsigned char *)calloc(A324721_LIM + 1, 1);
    size_t cnt = 0;
    for (uint32_t i = 2; i <= A324721_LIM; i++) {
        if (!s[i]) {
            cnt++;
            if ((uint64_t)i * i <= A324721_LIM)
                for (uint32_t j = i * i; j <= A324721_LIM; j += i) s[j] = 1;
        }
    }
    a324721_pr = (uint32_t *)malloc(cnt * sizeof(uint32_t));
    size_t c = 0;
    for (uint32_t i = 2; i <= A324721_LIM; i++)
        if (!s[i]) a324721_pr[c++] = i;
    a324721_npr = cnt;
    free(s);
}

static size_t a324721_len(const uint32_t *w, size_t n) {
    while (n > 0 && w[n - 1] == 0) n--;
    return n;
}

static unsigned a324721_bitlen(const uint32_t *w, size_t n) {
    if (n == 0) return 0;
    unsigned b = 0;
    uint32_t t = w[n - 1];
    while (t) { b++; t >>= 1; }
    return (unsigned)((n - 1) * 32 + b);
}

/* is A156552(v) deficient; v >= 2 */
static bool a324721_deficient(uint64_t v) {
    uint64_t x = v;
    size_t kk[32]; int ee[32]; int cnt = 0;
    for (size_t i = 0; i < a324721_npr; i++) {
        uint64_t p = a324721_pr[i];
        if (p * p > x) break;
        if (x % p == 0) {
            int e = 0;
            while (x % p == 0) { x /= p; e++; }
            kk[cnt] = i + 1; ee[cnt] = e; cnt++;
        }
    }
    if (x > 1) {
        size_t lo = 0, hi = a324721_npr;
        while (lo < hi) {
            size_t mid = (lo + hi) / 2;
            if (a324721_pr[mid] < x) lo = mid + 1; else hi = mid;
        }
        kk[cnt] = lo + 1; ee[cnt] = 1; cnt++;
    }
    size_t K = kk[cnt - 1];
    size_t ones = 0;
    for (int i = 0; i < cnt; i++) ones += (size_t)ee[i];
    size_t total = ones + K - 1;
    size_t n = (total + 31) / 32 + 1;
    uint32_t *w = (uint32_t *)calloc(n, sizeof(uint32_t));
    size_t so_far = 0;
    for (int i = 0; i < cnt; i++) {
        size_t start = so_far + (kk[i] - 1);
        for (int j = 0; j < ee[i]; j++) {
            size_t b = start + (size_t)j;
            w[b / 32] |= (uint32_t)1 << (b % 32);
        }
        so_far += (size_t)ee[i];
    }
    n = a324721_len(w, n);
    unsigned bl = a324721_bitlen(w, n);
    bool res;
    if (bl <= 40) {
        uint64_t d = 0;
        for (size_t i = n; i-- > 0;) d = (d << 32) | w[i];
        if (d == 0) { free(w); return false; }
        uint64_t y = d, sig = 1;
        for (size_t i = 0; i < a324721_npr; i++) {
            uint64_t p = a324721_pr[i];
            if (p * p > y) break;
            if (y % p == 0) {
                uint64_t term = 1, pw = 1;
                while (y % p == 0) { y /= p; pw *= p; term += pw; }
                sig *= term;
            }
        }
        if (y > 1) sig *= (y + 1);
        res = sig < 2 * d;
        free(w);
        return res;
    }
    /* strip the power of two exactly: d = 2^az * m, m odd */
    size_t az = 0;
    while (((w[az / 32] >> (az % 32)) & 1u) == 0) az++;
    {
        size_t ws = az / 32; unsigned bs = (unsigned)(az % 32);
        for (size_t j = 0; j + ws < n; j++) {
            uint32_t lo = w[j + ws] >> bs;
            uint32_t hi = 0;
            if (bs && j + ws + 1 < n) hi = w[j + ws + 1] << (32 - bs);
            w[j] = lo | hi;
        }
        for (size_t j = (n > ws ? n - ws : 0); j < n; j++) w[j] = 0;
        n = a324721_len(w, n);
    }
    if (n == 1 && w[0] == 1) { free(w); return true; }
    /* deficient iff sigma(m)/m < T where T = 2 / (2 - 2^-az) */
    double h = 1.0;
    for (size_t k = 0; k <= az && k < 2000; k++) h *= 0.5;
    double T = 1.0 / (1.0 - h);
    bl = a324721_bitlen(w, n);
    double r = 1.0;
    res = true;
    for (size_t i = 1; i < a324721_npr; i++) {
        double p = (double)a324721_pr[i];
        uint32_t pi = a324721_pr[i];
        if (r >= T) { res = false; break; }
        double t = (double)bl / (log(p) / log(2.0));
        double bound = r * exp(t * log1p(1.0 / (p - 1.0)));
        if (bound < T) { res = true; break; }
        uint64_t rem = 0;
        for (size_t j = n; j-- > 0;)
            rem = (((rem << 32) | w[j]) % pi);
        if (rem == 0) {
            int a = 0;
            while (rem == 0) {
                uint64_t rr = 0;
                for (size_t j = n; j-- > 0;) {
                    uint64_t cur = (rr << 32) | w[j];
                    w[j] = (uint32_t)(cur / pi);
                    rr = cur % pi;
                }
                a++;
                n = a324721_len(w, n);
                if (n == 0) break;
                rr = 0;
                for (size_t j = n; j-- > 0;)
                    rr = (((rr << 32) | w[j]) % pi);
                rem = rr;
            }
            double s = 1.0, term = 1.0;
            for (int j = 1; j <= a; j++) { term /= p; s += term; }
            r *= s;
            bl = a324721_bitlen(w, n);
            if (n == 1 && w[0] == 1) { res = r < T; break; }
        }
        if (i + 1 == a324721_npr) res = r < T;
    }
    free(w);
    return res;
}

seq_t a(idx_t n) {
    a324721_init();
    while (a324721_nterms < (size_t)n) {
        uint64_t v = a324721_nextv++;
        if (a324721_deficient(v)) {
            if (a324721_nterms == a324721_cap) {
                a324721_cap = a324721_cap ? a324721_cap * 2 : 1024;
                a324721_terms = (uint64_t *)realloc(a324721_terms, a324721_cap * sizeof(uint64_t));
            }
            a324721_terms[a324721_nterms++] = v;
        }
    }
    return (seq_t)a324721_terms[n - 1];
}
