/*
 * A366286  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A366285(i) = A366285(j) for all i, j >= 0, where A366285(n) is
 *          the denominator of n / A366275(n).
 * https://oeis.org/A366286
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = restricted growth transform of A366285, where A366285(n)
 *            = A366275(n)/gcd(n, A366275(n)), A366285(0) = 1; terms are
 *            numbered from 1 in order of first appearance
 * Range:     u8 n <= 65, u16 n <= 384, u32 n <= 13056, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

static idx_t A366275_rev(idx_t n)
{
    if (n == 0) return 0;
    unsigned tz = 0;
    while (((n >> tz) & 1ULL) == 0ULL) ++tz;
    idx_t m = n >> tz;
    idx_t rev = 0;
    while (m) {
        rev = (rev << 1) | (m & 1ULL);
        m >>= 1;
    }
    return rev << tz;
}

static uint64_t A366275_prime(unsigned k)
{
    unsigned cnt = 0;
    uint64_t c = 1;
    while (cnt < k) {
        ++c;
        bool ok = true;
        for (uint64_t d = 2; d * d <= c; ++d) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) ++cnt;
    }
    return c;
}

static uint64_t A366286_primes[70];
static bool A366286_pinit = false;

static seq_t A366275_a(idx_t n)
{
    if (!A366286_pinit) {
        for (unsigned i = 0; i < 70; ++i) A366286_primes[i] = A366275_prime(i + 1);
        A366286_pinit = true;
    }
    idx_t m = A366275_rev(n);
    if (m == 0) return (seq_t)1;

    unsigned pos[64];
    unsigned cnt = 0;
    unsigned bitpos = 1;
    idx_t t = m;
    while (t) {
        if (t & 1ULL) pos[cnt++] = bitpos;
        ++bitpos;
        t >>= 1;
    }

    seq_t result = 1;
    unsigned prev = 0;
    uint64_t p = 0;
    for (unsigned i = 0; i < cnt; ++i) {
        p = A366286_primes[i];
        unsigned e = pos[i] - prev - 1;
        for (unsigned j = 0; j < e; ++j) result *= (seq_t)p;
        prev = pos[i];
    }
    result *= (seq_t)p;
    return result;
}

#define A366286_H 16381

static seq_t *A366286_reps = 0;
static idx_t *A366286_nxt = 0;
static idx_t *A366286_ids = 0;
static idx_t A366286_cap = 0;
static idx_t A366286_nreps = 0;
static idx_t A366286_done = 0;
static idx_t A366286_head[A366286_H];

static void A366286_grow(idx_t need)
{
    idx_t nc = 2 * need + 16;
    seq_t *nr = mem_new(seq_t, nc);
    idx_t *nn = (idx_t *)malloc(sizeof(idx_t) * (size_t)nc);
    idx_t *ni = (idx_t *)malloc(sizeof(idx_t) * (size_t)nc);
    for (idx_t i = 0; i < A366286_nreps; ++i) {
        nr[i] = A366286_reps[i];
        nn[i] = A366286_nxt[i];
    }
    for (idx_t i = 0; i < A366286_done; ++i) ni[i] = A366286_ids[i];
    if (A366286_reps) mem_free(A366286_reps);
    if (A366286_nxt) free(A366286_nxt);
    if (A366286_ids) free(A366286_ids);
    A366286_reps = nr;
    A366286_nxt = nn;
    A366286_ids = ni;
    A366286_cap = nc;
}

seq_t a(idx_t n)
{
    if (n >= A366286_cap) A366286_grow(n + 1);
    while (A366286_done <= n) {
        idx_t k = A366286_done;
        seq_t v;
        if (k == 0) {
            v = 1;
        } else {
            seq_t av = A366275_a(k);
            seq_t g = gcd((seq_t)k, av);
            v = av / g;
        }
        idx_t h = (idx_t)(unsigned long long)(v % (seq_t)A366286_H);
        idx_t id = A366286_head[h];
        while (id) {
            if (A366286_reps[id - 1] == v) break;
            id = A366286_nxt[id - 1];
        }
        if (!id) {
            A366286_reps[A366286_nreps] = v;
            A366286_nxt[A366286_nreps] = A366286_head[h];
            ++A366286_nreps;
            A366286_head[h] = A366286_nreps;
            id = A366286_nreps;
        }
        A366286_ids[k] = id;
        ++A366286_done;
    }
    return (seq_t)A366286_ids[n];
}
