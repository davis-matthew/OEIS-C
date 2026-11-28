/*
 * A323371  Lexicographically earliest sequence such that for all i, j, a(i) =
 *          a(j) => f(i) = f(j) where f(n) = A295886(n) for all other numbers,
 *          except f(n) = 0 for odd primes.
 * https://oeis.org/A323371
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of f(n), where f(n)
 *            = 0 for odd primes and f(n) = [A003557(n), A023900(n)]
 *            otherwise; computed by scanning 1..n and numbering classes by
 *            first appearance
 * Range:     u8 n <= 373, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    uint64_t q, ph, tag, id;
    bool used;
} a323371_ent;

static a323371_ent *a323371_tab = NULL;
static size_t a323371_cap = 0, a323371_cnt = 0;
static uint64_t *a323371_ids = NULL;
static uint64_t a323371_done = 0, a323371_idcap = 0;

static size_t a323371_hash(uint64_t q, uint64_t ph, uint64_t tag) {
    uint64_t h = q * 0x9E3779B97F4A7C15ULL;
    h ^= (h >> 29);
    h += ph * 0xC2B2AE3D27D4EB4FULL;
    h ^= (h >> 31);
    h += tag * 0x165667B19E3779F9ULL;
    h ^= (h >> 27);
    h *= 0x94D049BB133111EBULL;
    h ^= (h >> 32);
    return (size_t)h;
}

static void a323371_insert_raw(const a323371_ent *e) {
    size_t i = a323371_hash(e->q, e->ph, e->tag) & (a323371_cap - 1);
    while (a323371_tab[i].used) i = (i + 1) & (a323371_cap - 1);
    a323371_tab[i] = *e;
}

static void a323371_grow(void) {
    size_t oldcap = a323371_cap;
    a323371_ent *old = a323371_tab;
    a323371_cap = oldcap ? oldcap * 2 : 1024;
    a323371_tab = (a323371_ent *)calloc(a323371_cap, sizeof(a323371_ent));
    for (size_t i = 0; i < oldcap; i++)
        if (old[i].used) a323371_insert_raw(&old[i]);
    free(old);
}

static uint64_t a323371_lookup(uint64_t q, uint64_t ph, uint64_t tag) {
    if ((a323371_cnt + 1) * 2 > a323371_cap) a323371_grow();
    size_t i = a323371_hash(q, ph, tag) & (a323371_cap - 1);
    while (a323371_tab[i].used) {
        if (a323371_tab[i].q == q && a323371_tab[i].ph == ph && a323371_tab[i].tag == tag)
            return a323371_tab[i].id;
        i = (i + 1) & (a323371_cap - 1);
    }
    a323371_ent e;
    e.q = q; e.ph = ph; e.tag = tag; e.id = (uint64_t)a323371_cnt + 1; e.used = true;
    a323371_tab[i] = e;
    a323371_cnt++;
    return e.id;
}

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n;
    if (N > a323371_done) {
        if (N + 1 > a323371_idcap) {
            uint64_t nc = a323371_idcap ? a323371_idcap : 1024;
            while (nc < N + 1) nc *= 2;
            a323371_ids = (uint64_t *)realloc(a323371_ids, nc * sizeof(uint64_t));
            a323371_idcap = nc;
        }
        for (uint64_t k = a323371_done + 1; k <= N; k++) {
            uint64_t m = k, rad = 1, ph = 1, om = 0;
            for (uint64_t p = 2; p * p <= m; p++) {
                if (m % p == 0) {
                    while (m % p == 0) m /= p;
                    rad *= p; ph *= (p - 1); om++;
                }
            }
            if (m > 1) { rad *= m; ph *= (m - 1); om++; }
            uint64_t q = k / rad;
            uint64_t id;
            if ((k & 1) && om == 1 && q == 1)
                id = a323371_lookup(0, 0, 0);
            else
                id = a323371_lookup(q, ph, om & 1);
            a323371_ids[k] = id;
        }
        a323371_done = N;
    }
    return (seq_t)a323371_ids[N];
}
