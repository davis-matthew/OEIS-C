/*
 * A063939  Numbers p from A001125 such that 2*p-3 is prime.
 * https://oeis.org/A063939
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th prime p in A001125 (primes with smallest primitive
 *            root 6) such that 2*p-3 is prime; found by search
 * Range:     u8 n <= 2, u16 n <= 79, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A001125_pw(uint64_t b, uint64_t e, uint64_t m) {
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = r * b % m;
        b = b * b % m;
        e >>= 1;
    }
    return r;
}

static bool A001125_isroot(uint64_t g, uint64_t p, const uint64_t *qs, int nq) {
    int i;
    for (i = 0; i < nq; i++)
        if (A001125_pw(g, (p - 1) / qs[i], p) == 1) return false;
    return true;
}

static uint64_t *A001125_terms = NULL;
static idx_t A001125_cnt = 0;

static void A001125_build(uint64_t L) {
    uint32_t *spf = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    uint64_t i, j, p;
    idx_t cap = 1024, cnt = 0;
    uint64_t *t = (uint64_t *)malloc((size_t)cap * sizeof(uint64_t));
    for (i = 2; i <= L; i++) {
        if (spf[i] == 0) {
            spf[i] = (uint32_t)i;
            if (i <= L / i)
                for (j = i * i; j <= L; j += i)
                    if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    for (p = 7; p <= L; p += 2) {
        uint64_t qs[64], m;
        int nq = 0;
        if (spf[p] != p) continue;
        m = p - 1;
        while (m > 1) {
            uint64_t q = spf[m];
            qs[nq++] = q;
            while (m % q == 0) m /= q;
        }
        if (A001125_isroot(2, p, qs, nq)) continue;
        if (A001125_isroot(3, p, qs, nq)) continue;
        if (A001125_isroot(5, p, qs, nq)) continue;
        if (!A001125_isroot(6, p, qs, nq)) continue;
        if (cnt == cap) {
            cap *= 2;
            t = (uint64_t *)realloc(t, (size_t)cap * sizeof(uint64_t));
        }
        t[cnt++] = p;
    }
    free(spf);
    free(A001125_terms);
    A001125_terms = t;
    A001125_cnt = cnt;
}

static uint64_t A001125_a(idx_t n) {
    static uint64_t L = 0;
    if (n < 1) return 0;
    while (A001125_cnt < n) {
        L = L ? L * 2 : (uint64_t)1 << 17;
        A001125_build(L);
    }
    return A001125_terms[n - 1];
}

static uint64_t a063939_mm(uint64_t a, uint64_t b, uint64_t m) {
    return (uint64_t)((unsigned __int128)a * b % m);
}

static uint64_t a063939_pm(uint64_t b, uint64_t e, uint64_t m) {
    uint64_t r = 1;
    b %= m;
    while (e) {
        if (e & 1) r = a063939_mm(r, b, m);
        b = a063939_mm(b, b, m);
        e >>= 1;
    }
    return r;
}

static bool a063939_isprime(uint64_t n) {
    static const uint64_t bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    uint64_t d, x;
    int s = 0, i, k;
    if (n < 2) return false;
    for (i = 0; i < 12; i++) {
        if (n == bases[i]) return true;
        if (n % bases[i] == 0) return false;
    }
    d = n - 1;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (i = 0; i < 12; i++) {
        x = a063939_pm(bases[i], d, n);
        if (x == 1 || x == n - 1) continue;
        for (k = 1; k < s; k++) {
            x = a063939_mm(x, x, n);
            if (x == n - 1) break;
        }
        if (k == s) return false;
    }
    return true;
}

static uint64_t *a063939_found = NULL;
static idx_t a063939_nf = 0, a063939_cap = 0, a063939_scan = 0;

seq_t a(idx_t n) {
    if (n < 1) return 0;
    while (a063939_nf < n) {
        uint64_t p;
        a063939_scan++;
        p = A001125_a(a063939_scan);
        if (p >= 2 && a063939_isprime(2 * p - 3)) {
            if (a063939_nf == a063939_cap) {
                a063939_cap = a063939_cap ? a063939_cap * 2 : 256;
                a063939_found = (uint64_t *)realloc(a063939_found, (size_t)a063939_cap * sizeof(uint64_t));
            }
            a063939_found[a063939_nf++] = p;
        }
    }
    return (seq_t)a063939_found[n - 1];
}
