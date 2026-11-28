/*
 * A304087  Divisor-or-multiple permutation of squarefree numbers: a(n) =
 *          A019565(A304083(n)).
 * https://oeis.org/A304087
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A019565(A304083(n)); A304083 by direct simulation
 *            (submask/supermask greedy search), A019565(m) = Product_{k in
 *            bits of m} prime(k+1)
 * Range:     u8 n <= 15, u16 n <= 59, u32 n <= 459, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static const uint32_t A019565_primes[64] = {
    2, 3, 5, 7, 11, 13, 17, 19,
    23, 29, 31, 37, 41, 43, 47, 53,
    59, 61, 67, 71, 73, 79, 83, 89,
    97, 101, 103, 107, 109, 113, 127, 131,
    137, 139, 149, 151, 157, 163, 167, 173,
    179, 181, 191, 193, 197, 199, 211, 223,
    227, 229, 233, 239, 241, 251, 257, 263,
    269, 271, 277, 281, 283, 293, 307, 311
};

static uint64_t *tm_terms = 0;
static uint64_t tm_len = 0, tm_cap = 0;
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

static uint64_t A304083_term(uint64_t n)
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
    uint64_t m = A304083_term((uint64_t)n);
    seq_t result = 1;
    unsigned bit = 0;
    while (m != 0) {
        if (m & 1ULL) result *= (seq_t)A019565_primes[bit];
        m >>= 1;
        ++bit;
    }
    return result;
}
