/*
 * A292588  Compound filter: a(n) = P(A292582(n), A292583(n)), where P(n,k) is
 *          sequence A000027 used as a pairing function.
 * https://oeis.org/A292588
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = P(A292582(n), A292583(n)) = (2 + (x+y)^2 - x - 3*y)/2
 *            with x = A292582(n), y = A292583(n). Computed by a sieve over k
 *            = 1..n: walk the A005940-tree trajectory k -> (k even ? k/2 :
 *            A064989(k)) down to 1, collect the multiset of run lengths of
 *            terms == 0 (mod 4) and == 3 (mod 4), and number...
 * Range:     u8 n <= 166, u16 n <= 3342, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    uint32_t *pool; size_t pool_len, pool_cap;
    size_t *offs; uint32_t *lens; uint32_t nkeys, keys_cap;
    int32_t *slots; size_t hsize;
} A292588_tab;

static uint32_t *A292588_spf = NULL, *A292588_pidx = NULL, *A292588_primes = NULL;
static uint32_t *A292588_id0 = NULL, *A292588_id3 = NULL;
static uint64_t A292588_cap = 0;

static void A292588_tab_init(A292588_tab *t, size_t expect)
{
    size_t h = 16;
    while (h < 2 * expect + 16) h <<= 1;
    t->hsize = h;
    t->slots = (int32_t *)malloc(h * sizeof(int32_t));
    for (size_t i = 0; i < h; i++) t->slots[i] = -1;
    t->pool_cap = 1024; t->pool_len = 0;
    t->pool = (uint32_t *)malloc(t->pool_cap * sizeof(uint32_t));
    t->keys_cap = 256; t->nkeys = 0;
    t->offs = (size_t *)malloc(t->keys_cap * sizeof(size_t));
    t->lens = (uint32_t *)malloc(t->keys_cap * sizeof(uint32_t));
}

static void A292588_tab_free(A292588_tab *t)
{
    free(t->slots); free(t->pool); free(t->offs); free(t->lens);
}

static uint32_t A292588_lookup(A292588_tab *t, const uint32_t *arr, uint32_t len)
{
    uint64_t h = 1469598103934665603ULL ^ len;
    for (uint32_t i = 0; i < len; i++) { h ^= arr[i]; h *= 1099511628211ULL; }
    size_t mask = t->hsize - 1, pos = (size_t)(h & mask);
    for (;;) {
        int32_t s = t->slots[pos];
        if (s < 0) break;
        if (t->lens[s] == len &&
            (len == 0 || memcmp(t->pool + t->offs[s], arr, len * sizeof(uint32_t)) == 0))
            return (uint32_t)s + 1;
        pos = (pos + 1) & mask;
    }
    if (t->nkeys == t->keys_cap) {
        t->keys_cap *= 2;
        t->offs = (size_t *)realloc(t->offs, t->keys_cap * sizeof(size_t));
        t->lens = (uint32_t *)realloc(t->lens, t->keys_cap * sizeof(uint32_t));
    }
    while (t->pool_len + len > t->pool_cap) {
        t->pool_cap *= 2;
        t->pool = (uint32_t *)realloc(t->pool, t->pool_cap * sizeof(uint32_t));
    }
    if (len) memcpy(t->pool + t->pool_len, arr, len * sizeof(uint32_t));
    t->offs[t->nkeys] = t->pool_len;
    t->lens[t->nkeys] = len;
    t->pool_len += len;
    t->slots[pos] = (int32_t)t->nkeys;
    t->nkeys++;
    return t->nkeys;
}

static uint64_t A292588_parent(uint64_t m)
{
    if ((m & 1) == 0) return m >> 1;
    uint64_t r = 1;
    while (m > 1) {
        uint32_t p = A292588_spf[m];
        r *= A292588_primes[A292588_pidx[p] - 1];
        m /= p;
    }
    return r;
}

static void A292588_sort(uint32_t *v, uint32_t len)
{
    for (uint32_t i = 1; i < len; i++) {
        uint32_t x = v[i]; uint32_t j = i;
        while (j > 0 && v[j - 1] > x) { v[j] = v[j - 1]; j--; }
        v[j] = x;
    }
}

static void A292588_build(uint64_t N)
{
    free(A292588_spf); free(A292588_pidx); free(A292588_primes);
    free(A292588_id0); free(A292588_id3);
    A292588_spf = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    A292588_pidx = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    A292588_primes = (uint32_t *)malloc((N + 2) * sizeof(uint32_t));
    A292588_id0 = (uint32_t *)malloc((N + 1) * sizeof(uint32_t));
    A292588_id3 = (uint32_t *)malloc((N + 1) * sizeof(uint32_t));
    uint32_t np = 0;
    for (uint64_t i = 2; i <= N; i++) {
        if (A292588_spf[i] == 0) {
            A292588_pidx[i] = np;
            A292588_primes[np++] = (uint32_t)i;
            for (uint64_t j = i; j <= N; j += i)
                if (A292588_spf[j] == 0) A292588_spf[j] = (uint32_t)i;
        }
    }
    A292588_tab t0, t3;
    A292588_tab_init(&t0, (size_t)N);
    A292588_tab_init(&t3, (size_t)N);
    size_t bcap = 64;
    uint32_t *r0 = (uint32_t *)malloc(bcap * sizeof(uint32_t));
    uint32_t *r3 = (uint32_t *)malloc(bcap * sizeof(uint32_t));
    for (uint64_t k = 1; k <= N; k++) {
        uint32_t n0 = 0, n3 = 0, c0 = 0, c3 = 0;
        uint64_t m = k;
        while (m > 1) {
            if (n0 + 2 >= bcap || n3 + 2 >= bcap) {
                bcap *= 2;
                r0 = (uint32_t *)realloc(r0, bcap * sizeof(uint32_t));
                r3 = (uint32_t *)realloc(r3, bcap * sizeof(uint32_t));
            }
            unsigned res = (unsigned)(m & 3);
            if (res == 0) c0++; else if (c0) { r0[n0++] = c0; c0 = 0; }
            if (res == 3) c3++; else if (c3) { r3[n3++] = c3; c3 = 0; }
            m = A292588_parent(m);
        }
        if (c0) r0[n0++] = c0;
        if (c3) r3[n3++] = c3;
        A292588_sort(r0, n0);
        A292588_sort(r3, n3);
        A292588_id0[k] = A292588_lookup(&t0, r0, n0);
        A292588_id3[k] = A292588_lookup(&t3, r3, n3);
    }
    free(r0); free(r3);
    A292588_tab_free(&t0); A292588_tab_free(&t3);
    A292588_cap = N;
}

seq_t a(idx_t n)
{
    if (n > A292588_cap) {
        uint64_t N = (uint64_t)n;
        if (N < 2 * A292588_cap) N = 2 * A292588_cap;
        if (N < 1024) N = 1024;
        A292588_build(N);
    }
    seq_t x = (seq_t)A292588_id0[n];
    seq_t y = (seq_t)A292588_id3[n];
    seq_t s = x + y;
    return (2 + s * s - x - 3 * y) / 2;
}
