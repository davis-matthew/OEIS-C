/*
 * A053212  Number of divisors of the minimal numbers (A007416).
 * https://oeis.org/A053212
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, nice
 * Formula:   a(n) = A000005(A007416(n)). A DP over the primes 2,3,5,... finds
 *            best[d], the least number below 2^128 with exactly d divisors.
 *            The (best[d], d) pairs are sorted by best[d], and a(n) is the d
 *            of the n-th pair. The arithmetic is done in unsigned __int128,
 *            whatever seq_t is, because A007416(n) is f...
 * Range:     u8 n <= 94, u16 n <= 2040, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef unsigned __int128 A053212_u128;

typedef struct {
    A053212_u128 val;
    uint64_t key;
} A053212_pair;

static A053212_pair *t_ent;
static idx_t t_cnt, t_cap;
static idx_t *t_ht;
static size_t t_hcap;

static size_t A053212_hash(uint64_t d)
{
    uint64_t h = d * 0x9E3779B97F4A7C15ULL;
    h ^= h >> 29;
    return (size_t)(h & (uint64_t)(t_hcap - 1));
}

static void A053212_rehash(void)
{
    size_t i;
    idx_t j;
    free(t_ht);
    t_hcap *= 2;
    t_ht = (idx_t *)calloc(t_hcap, sizeof(idx_t));
    for (j = 0; j < t_cnt; j++) {
        i = A053212_hash(t_ent[j].key);
        while (t_ht[i] != 0) i = (i + 1) & (t_hcap - 1);
        t_ht[i] = j + 1;
    }
}

static void A053212_upsert(uint64_t d, A053212_u128 w)
{
    size_t i = A053212_hash(d);
    while (t_ht[i] != 0) {
        idx_t pos = t_ht[i] - 1;
        if (t_ent[pos].key == d) {
            if (w < t_ent[pos].val) t_ent[pos].val = w;
            return;
        }
        i = (i + 1) & (t_hcap - 1);
    }
    if (t_cnt == t_cap) {
        t_cap *= 2;
        t_ent = (A053212_pair *)realloc(t_ent, (size_t)t_cap * sizeof(A053212_pair));
    }
    t_ent[t_cnt].key = d;
    t_ent[t_cnt].val = w;
    t_ht[i] = t_cnt + 1;
    t_cnt++;
    if (t_cnt * 2 > (idx_t)t_hcap) A053212_rehash();
}

static uint64_t A053212_next_prime(uint64_t p)
{
    for (;;) {
        uint64_t f;
        bool ok = true;
        p++;
        if (p < 2) continue;
        for (f = 2; f * f <= p; f++)
            if (p % f == 0) { ok = false; break; }
        if (ok) return p;
    }
}

static int A053212_cmp(const void *x, const void *y)
{
    const A053212_pair *a1 = (const A053212_pair *)x;
    const A053212_pair *b1 = (const A053212_pair *)y;
    if (a1->val < b1->val) return -1;
    if (a1->val > b1->val) return 1;
    return 0;
}

static bool s_built = false;

static void A053212_build(void)
{
    A053212_u128 B = (A053212_u128)0 - 1;
    A053212_u128 prim = 1;
    uint64_t p = 1;
    idx_t j;

    t_cap = 1024;
    t_cnt = 0;
    t_ent = (A053212_pair *)malloc((size_t)t_cap * sizeof(A053212_pair));
    t_hcap = 4096;
    t_ht = (idx_t *)calloc(t_hcap, sizeof(idx_t));
    A053212_upsert(1, (A053212_u128)1);

    for (;;) {
        A053212_u128 Bp;
        idx_t c;
        A053212_u128 *snap;
        uint64_t *skey;
        p = A053212_next_prime(p);
        if (prim > B / p) break;
        prim *= p;
        Bp = B / p;
        c = t_cnt;
        snap = (A053212_u128 *)malloc((size_t)c * sizeof(A053212_u128));
        skey = (uint64_t *)malloc((size_t)c * sizeof(uint64_t));
        for (j = 0; j < c; j++) { snap[j] = t_ent[j].val; skey[j] = t_ent[j].key; }
        for (j = 0; j < c; j++) {
            A053212_u128 w = snap[j];
            uint64_t d = skey[j];
            uint64_t e = 1;
            while (w <= Bp) {
                w *= p;
                A053212_upsert(d * (e + 1), w);
                e++;
            }
        }
        free(snap);
        free(skey);
    }
    free(t_ht);
    t_ht = NULL;
    qsort(t_ent, (size_t)t_cnt, sizeof(A053212_pair), A053212_cmp);
    s_built = true;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (!s_built) A053212_build();
    if (n > t_cnt) return (seq_t)0;
    return (seq_t)t_ent[n - 1].key;
}
