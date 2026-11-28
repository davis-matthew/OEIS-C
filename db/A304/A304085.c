/*
 * A304085  Divisor-or-multiple permutation of natural numbers: a(n) =
 *          A052330(A304083(n)).
 * https://oeis.org/A304085
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A052330(A304083(n)); A304083 by direct simulation,
 *            A052330 as product of Fermi-Dirac primes over set bits
 * Range:     u8 n <= 15, u16 n <= 59, u32 n <= 954, u64 n <= 16383,
 *            u128 n <= 16383, big any n
 * Validated: full, pass, 16384 terms through n = 16383 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define A052330_MAX_B 64

static seq_t A052330_b[A052330_MAX_B];
static idx_t A052330_b_len = 0;

static bool A052330_rep_rec(seq_t m, idx_t last)
{
    if (m == (seq_t)1)
        return true;
    if (last == (idx_t)0)
        return false;

    seq_t factor = A052330_b[last - 1];

    if (m % factor == (seq_t)0 && A052330_rep_rec(m / factor, last - 1))
        return true;

    return A052330_rep_rec(m, last - 1);
}

static void A052330_compute_b_upto(idx_t k)
{
    if (k < A052330_b_len)
        return;

    for (idx_t i = A052330_b_len; i <= k; ++i) {
        seq_t m = 2;
        while (A052330_rep_rec(m, i))
            ++m;
        A052330_b[i] = m;
    }
    A052330_b_len = k + 1;
}

static seq_t A052330_a(idx_t n)
{
    if (n == (idx_t)0)
        return (seq_t)1;

    idx_t maxbit = 0;
    {
        idx_t t = n;
        while (t > 1) { t >>= 1; maxbit++; }
    }
    A052330_compute_b_upto(maxbit);

    seq_t res = 1;
    for (idx_t i = 0; (n >> i) != 0; ++i) {
        if ((n >> i) & (idx_t)1)
            res *= A052330_b[i];
    }
    return res;
}

static uint64_t *tm_terms = 0;
static idx_t tm_len = 0, tm_cap = 0;
static unsigned char *tm_used = 0;
static uint64_t tm_usedcap = 0;

static void tm_ensure_used(uint64_t v)
{
    if (v < tm_usedcap) return;
    uint64_t nc = tm_usedcap ? tm_usedcap : 1024;
    while (nc <= v) nc <<= 1;
    unsigned char *p = (unsigned char *)realloc(tm_used, (size_t)nc);
    memset(p + tm_usedcap, 0, (size_t)(nc - tm_usedcap));
    tm_used = p;
    tm_usedcap = nc;
}

static unsigned tm_bl(uint64_t x)
{
    unsigned L = 0;
    while (x) { L++; x >>= 1; }
    return L;
}

static uint64_t tm_f(uint64_t k)
{
    unsigned L = tm_bl(k);
    return (((uint64_t)3) << (L - 1)) - 1 - k;
}

static uint64_t tm_next(uint64_t a)
{
    uint64_t best = 0;
    int found = 0;
    uint64_t bf = 0;
    uint64_t s = a;
    while (s) {
        if (!tm_used[s]) {
            uint64_t f = tm_f(s);
            if (!found || f < bf) { found = 1; bf = f; best = s; }
        }
        s = (s - 1) & a;
    }
    if (found) return best;
    unsigned L0 = tm_bl(a);
    if (L0 == 0) L0 = 1;
    for (unsigned L = L0; L < 63; L++) {
        uint64_t full = (((uint64_t)1) << L) - 1;
        uint64_t m = full & ~a;
        if (L > tm_bl(a)) m &= ~(((uint64_t)1) << (L - 1));
        tm_ensure_used(full);
        uint64_t t = 0;
        for (;;) {
            uint64_t k = full ^ t;
            if (k != 0 && !tm_used[k]) return k;
            if (t == m) break;
            t = (t - m) & m;
        }
    }
    return 0;
}

static uint64_t A304083_a(idx_t n)
{
    if (tm_len == 0) {
        tm_cap = 1024;
        tm_terms = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)tm_cap);
        tm_ensure_used(1023);
        tm_terms[0] = 0;
        tm_used[0] = 1;
        tm_len = 1;
    }
    while (tm_len <= n) {
        uint64_t v = tm_next(tm_terms[tm_len - 1]);
        tm_ensure_used(v);
        tm_used[v] = 1;
        if (tm_len >= tm_cap) {
            tm_cap *= 2;
            tm_terms = (uint64_t *)realloc(tm_terms, sizeof(uint64_t) * (size_t)tm_cap);
        }
        tm_terms[tm_len++] = v;
    }
    return tm_terms[n];
}

seq_t a(idx_t n)
{
    return A052330_a((idx_t)A304083_a(n));
}
