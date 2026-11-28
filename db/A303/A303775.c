/*
 * A303775  Permutation of nonnegative integers: Minimal subset/superset
 *          bitmask transform of Blue code, A193231.
 * https://oeis.org/A303775
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(0)=0; a(n) = the unused submask k of a(n-1) with minimal
 *            A193231(k), else the unused supermask with minimal A193231(k)
 *            (computed by simulation)
 * Range:     u8 n <= 250, u16 n <= 16383, u32 n <= 16383, u64 n <= 16383,
 *            u128 n <= 16383, big any n
 * Validated: full, pass, 16384 terms through n = 16383 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A303775_blue(uint64_t t)
{
    uint64_t res = 0, mask = 1;
    while (t) {
        if (t & 1) res ^= mask;
        mask = (mask << 1) ^ mask;
        t >>= 1;
    }
    return res;
}

static unsigned char *A303775_used = 0;
static size_t A303775_cap = 0;
static uint64_t *A303775_seq = 0;
static size_t A303775_len = 0, A303775_scap = 0;

static int A303775_isused(uint64_t k)
{
    return k < A303775_cap && A303775_used[k];
}

static void A303775_mark(uint64_t k)
{
    if (k >= A303775_cap) {
        size_t nc = A303775_cap ? A303775_cap : 1024;
        while (nc <= k) nc *= 2;
        A303775_used = (unsigned char *)realloc(A303775_used, nc);
        for (size_t i = A303775_cap; i < nc; i++) A303775_used[i] = 0;
        A303775_cap = nc;
    }
    A303775_used[k] = 1;
}

static uint64_t A303775_next(uint64_t m)
{
    int found = 0;
    uint64_t best = 0, bestf = 0;
    uint64_t s = m;
    while (s) {
        s = (s - 1) & m;
        if (!A303775_isused(s)) {
            uint64_t f = A303775_blue(s);
            if (!found || f < bestf) { found = 1; best = s; bestf = f; }
        }
    }
    if (found) return best;

    unsigned len = 0;
    { uint64_t t = m; while (t) { len++; t >>= 1; } }
    if (len < 1) len = 1;
    for (unsigned L = len; ; L++) {
        uint64_t top = (uint64_t)1 << (L - 1);
        uint64_t base = m | top;
        uint64_t freeb = (top - 1) & ~m;
        uint64_t sub = freeb;
        for (;;) {
            uint64_t k = base | sub;
            if (k != m && !A303775_isused(k)) {
                uint64_t f = A303775_blue(k);
                if (!found || f < bestf) { found = 1; best = k; bestf = f; }
            }
            if (!sub) break;
            sub = (sub - 1) & freeb;
        }
        if (found) return best;
    }
}

seq_t a(idx_t n)
{
    if (A303775_len == 0) {
        A303775_scap = 1024;
        A303775_seq = (uint64_t *)malloc(A303775_scap * sizeof(uint64_t));
        A303775_seq[0] = 0;
        A303775_len = 1;
        A303775_mark(0);
    }
    while (A303775_len <= (size_t)n) {
        uint64_t v = A303775_next(A303775_seq[A303775_len - 1]);
        if (A303775_len >= A303775_scap) {
            A303775_scap *= 2;
            A303775_seq = (uint64_t *)realloc(A303775_seq, A303775_scap * sizeof(uint64_t));
        }
        A303775_seq[A303775_len++] = v;
        A303775_mark(v);
    }
    return (seq_t)A303775_seq[n];
}
