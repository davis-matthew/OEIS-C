/*
 * A398925  Nonsquarefree m, with 2*m being in the range of reduced totient
 *          function (A002322), such that there exists no k such that
 *          A046073(k) = m.
 * https://oeis.org/A398925
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search over nonsquarefree m: 2*m is a value of A002322
 *            (Carmichael lambda) and m is not a value of A046073, i.e. m is
 *            not 2^j times a product of (p-1)*p^(e-1)/2 over distinct odd
 *            primes p
 * Range:     u8 none, u16 n <= 402, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   gcd_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/gcd_u64.h"

#define A398925_MAXD 262144

static uint64_t a398925_divs[A398925_MAXD];
static uint64_t a398925_cp[A398925_MAXD];
static uint64_t a398925_cd[A398925_MAXD];
static size_t a398925_nc;
static uint64_t a398925_mp[64];
static int a398925_mc;
static uint64_t a398925_used[64];
static int a398925_nu;

static bool a398925_isprime(uint64_t n) {
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    for (uint64_t p = 3; p * p <= n; p += 2)
        if (n % p == 0) return false;
    return true;
}

static int a398925_factor(uint64_t n, uint64_t *pr, int *ex) {
    int c = 0;
    for (uint64_t p = 2; p * p <= n; p += (p == 2 ? 1 : 2)) {
        if (n % p == 0) {
            int e = 0;
            while (n % p == 0) { n /= p; e++; }
            pr[c] = p; ex[c] = e; c++;
        }
    }
    if (n > 1) { pr[c] = n; ex[c] = 1; c++; }
    return c;
}

static size_t a398925_divisors(const uint64_t *pr, const int *ex, int c) {
    size_t cnt = 1;
    a398925_divs[0] = 1;
    for (int i = 0; i < c; i++) {
        size_t cur = cnt;
        uint64_t pw = 1;
        for (int e = 1; e <= ex[i]; e++) {
            pw *= pr[i];
            for (size_t j = 0; j < cur; j++)
                a398925_divs[cnt++] = a398925_divs[j] * pw;
        }
    }
    return cnt;
}

/* is N a value of Carmichael lambda */
static bool a398925_in_lambda(uint64_t N) {
    if (N == 1) return true;
    if (N % 2) return false;
    uint64_t pr[32]; int ex[32];
    int c = a398925_factor(N, pr, ex);
    size_t nd = a398925_divisors(pr, ex, c);
    uint64_t l;
    uint64_t p2 = 1;
    { uint64_t t = N; while (t % 2 == 0) { t /= 2; p2 *= 2; } }
    l = p2;
    for (size_t i = 0; i < nd; i++) {
        uint64_t d = a398925_divs[i];
        if (d % 2 || d < 2) continue;
        uint64_t p = d + 1;
        if (!a398925_isprime(p)) continue;
        uint64_t lv = d, t = N / d;
        while (t % p == 0) { lv *= p; t /= p; }
        l = l / gcd_u64(l, lv) * lv;
    }
    return l == N;
}

/* can r be written as 2^j times a product of unused contributions d (each d | r) */
static bool a398925_rec(uint64_t r) {
    uint64_t q = 0;
    for (int i = a398925_mc - 1; i >= 0; i--)
        if (a398925_mp[i] != 2 && r % a398925_mp[i] == 0) { q = a398925_mp[i]; break; }
    if (q == 0) return true; /* r is a power of 2: supplied by the 2^e factor */
    for (size_t i = 0; i < a398925_nc; i++) {
        uint64_t d = a398925_cd[i];
        if (d % q || r % d) continue;
        uint64_t p = a398925_cp[i];
        bool u = false;
        for (int j = 0; j < a398925_nu; j++) if (a398925_used[j] == p) { u = true; break; }
        if (u) continue;
        a398925_used[a398925_nu++] = p;
        bool ok = a398925_rec(r / d);
        a398925_nu--;
        if (ok) return true;
    }
    return false;
}

/* is m a value of A046073 */
static bool a398925_in_a046073(uint64_t m) {
    int ex[64];
    a398925_mc = a398925_factor(m, a398925_mp, ex);
    size_t nd = a398925_divisors(a398925_mp, ex, a398925_mc);
    a398925_nc = 0;
    for (size_t i = 0; i < nd; i++) {
        uint64_t d = a398925_divs[i];
        if (d < 2) continue;
        uint64_t p = 2 * d + 1;
        if (a398925_isprime(p) && a398925_nc < A398925_MAXD) {
            a398925_cp[a398925_nc] = p; a398925_cd[a398925_nc] = d; a398925_nc++;
        }
    }
    for (int i = 0; i < a398925_mc; i++) {
        uint64_t p = a398925_mp[i];
        if (p == 2) continue;
        uint64_t pe = 1;
        for (int e = 2; e <= ex[i] + 1; e++) {
            pe *= p;
            uint64_t d = (p - 1) / 2 * pe;
            if (d > 1 && m % d == 0 && a398925_nc < A398925_MAXD) {
                a398925_cp[a398925_nc] = p; a398925_cd[a398925_nc] = d; a398925_nc++;
            }
        }
    }
    a398925_nu = 0;
    return a398925_rec(m);
}

static bool a398925_sqfree(uint64_t m) {
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return false;
        }
    }
    return true;
}

seq_t a(idx_t n) {
    static uint64_t *found = 0;
    static size_t cnt = 0, cap = 0;
    static uint64_t cur = 0;
    while (cnt < (size_t)n) {
        cur++;
        uint64_t m = cur;
        if (m < 4) continue;
        if (a398925_sqfree(m)) continue;
        if (!a398925_in_lambda(2 * m)) continue;
        if (a398925_in_a046073(m)) continue;
        if (cnt == cap) {
            cap = cap ? cap * 2 : 64;
            found = (uint64_t *)realloc(found, cap * sizeof(uint64_t));
        }
        found[cnt++] = m;
    }
    return (seq_t)found[n - 1];
}
