/*
 * A304089  Binary weight of A304083.
 * https://oeis.org/A304089
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A000120(A304083(n)), the binary weight of A304083(n);
 *            A304083 is computed by direct simulation
 * Range:     u8 n <= 16383, u16 n <= 16383, u32 n <= 16383, u64 n <= 16383,
 *            u128 n <= 16383, big any n
 * Validated: full, pass, 16384 terms through n = 16383 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *A304083_terms = 0;
static idx_t A304083_len = 0, A304083_cap = 0;
static unsigned char *A304083_used = 0;
static uint64_t A304083_usedcap = 0;

static void A304083_ensure_used(uint64_t v)
{
    if (v < A304083_usedcap) return;
    uint64_t nc = A304083_usedcap ? A304083_usedcap : 1024;
    while (nc <= v) nc <<= 1;
    unsigned char *p = (unsigned char *)realloc(A304083_used, (size_t)nc);
    memset(p + A304083_usedcap, 0, (size_t)(nc - A304083_usedcap));
    A304083_used = p;
    A304083_usedcap = nc;
}

static unsigned A304083_bl(uint64_t x)
{
    unsigned L = 0;
    while (x) { L++; x >>= 1; }
    return L;
}

static uint64_t A304083_f(uint64_t k)
{
    unsigned L = A304083_bl(k);
    return (((uint64_t)3) << (L - 1)) - 1 - k;
}

static uint64_t A304083_next(uint64_t a)
{
    uint64_t best = 0;
    int found = 0;
    uint64_t bf = 0;
    uint64_t s = a;
    while (s) {
        if (!A304083_used[s]) {
            uint64_t f = A304083_f(s);
            if (!found || f < bf) { found = 1; bf = f; best = s; }
        }
        s = (s - 1) & a;
    }
    if (found) return best;
    unsigned L0 = A304083_bl(a);
    if (L0 == 0) L0 = 1;
    for (unsigned L = L0; L < 63; L++) {
        uint64_t full = (((uint64_t)1) << L) - 1;
        uint64_t m = full & ~a;
        if (L > A304083_bl(a)) m &= ~(((uint64_t)1) << (L - 1));
        A304083_ensure_used(full);
        uint64_t t = 0;
        for (;;) {
            uint64_t k = full ^ t;
            if (k != 0 && !A304083_used[k]) return k;
            if (t == m) break;
            t = (t - m) & m;
        }
    }
    return 0;
}

static uint64_t A304083_a(idx_t n)
{
    if (A304083_len == 0) {
        A304083_cap = 1024;
        A304083_terms = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)A304083_cap);
        A304083_ensure_used(1023);
        A304083_terms[0] = 0;
        A304083_used[0] = 1;
        A304083_len = 1;
    }
    while (A304083_len <= n) {
        uint64_t v = A304083_next(A304083_terms[A304083_len - 1]);
        A304083_ensure_used(v);
        A304083_used[v] = 1;
        if (A304083_len >= A304083_cap) {
            A304083_cap *= 2;
            A304083_terms = (uint64_t *)realloc(A304083_terms, sizeof(uint64_t) * (size_t)A304083_cap);
        }
        A304083_terms[A304083_len++] = v;
    }
    return A304083_terms[n];
}

seq_t a(idx_t n)
{
    uint64_t v = A304083_a(n);
    unsigned c = 0;
    while (v) {
        c += (unsigned)(v & 1);
        v >>= 1;
    }
    return (seq_t)c;
}
