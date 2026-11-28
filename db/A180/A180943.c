/*
 * A180943  Odd composite numbers m for which
 *          12*|A000367((m+1)/2)|==(-1)^{(m-1)/ 2}* A002445((m+1)/2) (mod m).
 * https://oeis.org/A180943
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th odd composite m with 12*|A000367((m+1)/2)| ==
 *            (-1)^((m-1)/2)*A002445((m+1)/2) (mod m). Computed by a search.
 *            Using Faulhaber's formula, the congruence is equivalent to
 *            m^2/gcd(m,A002445((m+1)/2)) dividing 12*S - m, where S =
 *            Sum_{j<m} j^(m+1) (mod m^2)
 * Range:     u8 n <= 2, u16 n <= 43, u32 n <= 43, u64 n <= 43, u128 n <= 43,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 43 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *a180943_terms = NULL;
static size_t a180943_nt = 0, a180943_tcap = 0;
static uint64_t a180943_cur = 1;
static uint32_t *a180943_spf = NULL;
static uint64_t *a180943_pw = NULL;
static uint64_t a180943_cap = 0;

static void a180943_ensure(uint64_t m) {
    uint64_t newcap, i, j;
    if (m + 1 <= a180943_cap) return;
    newcap = a180943_cap * 2;
    if (newcap < m + 1024) newcap = m + 1024;
    free(a180943_spf);
    free(a180943_pw);
    a180943_spf = (uint32_t *)calloc((size_t)newcap, sizeof(uint32_t));
    a180943_pw = (uint64_t *)calloc((size_t)newcap, sizeof(uint64_t));
    for (i = 2; i < newcap; i++) {
        if (a180943_spf[i] == 0) {
            for (j = i; j < newcap; j += i)
                if (a180943_spf[j] == 0) a180943_spf[j] = (uint32_t)i;
        }
    }
    a180943_cap = newcap;
}

static uint64_t a180943_mulmod(uint64_t x, uint64_t y, uint64_t mod) {
    return (uint64_t)(((unsigned __int128)x * y) % mod);
}

static uint64_t a180943_powmod(uint64_t b, uint64_t e, uint64_t mod) {
    uint64_t r = 1 % mod;
    b %= mod;
    while (e) {
        if (e & 1) r = a180943_mulmod(r, b, mod);
        b = a180943_mulmod(b, b, mod);
        e >>= 1;
    }
    return r;
}

static int a180943_test(uint64_t m) {
    uint64_t m2 = m * m, S = 0, j, W, Dm = 1, t, q, div;
    a180943_pw[1] = 1 % m2;
    S = a180943_pw[1];
    for (j = 2; j < m; j++) {
        uint64_t p = a180943_spf[j];
        if (p == j) a180943_pw[j] = a180943_powmod(j, m + 1, m2);
        else a180943_pw[j] = a180943_mulmod(a180943_pw[p], a180943_pw[j / p], m2);
        S += a180943_pw[j];
        if (S >= m2) S -= m2;
    }
    W = (a180943_mulmod(12, S, m2) + m2 - m % m2) % m2;
    t = m;
    while (t > 1) {
        q = a180943_spf[t];
        while (t % q == 0) t /= q;
        if ((m + 1) % (q - 1) == 0) Dm *= q;
    }
    div = m2 / Dm;
    return W % div == 0;
}

seq_t a(idx_t n) {
    while (a180943_nt < (size_t)n) {
        uint64_t m = a180943_cur + 2;
        if (m < 3) m = 3;
        a180943_cur = m;
        a180943_ensure(m);
        if (a180943_spf[m] == m) continue; /* prime */
        if (a180943_test(m)) {
            if (a180943_nt == a180943_tcap) {
                a180943_tcap = a180943_tcap ? a180943_tcap * 2 : 64;
                a180943_terms = (uint64_t *)realloc(a180943_terms, a180943_tcap * sizeof(uint64_t));
            }
            a180943_terms[a180943_nt++] = m;
        }
    }
    return (seq_t)a180943_terms[(size_t)n - 1];
}
