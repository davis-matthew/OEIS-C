/*
 * A373150  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => f(i) = f(j), where f(1) = 1, and for n>1, f(n) = [A003415(n),
 *          A085731(n), A373148(n)], for all i, j >= 1.
 * https://oeis.org/A373150
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth transform of f(n) = [A003415(n),
 *            A085731(n), A373148(n)] for n>1, f(1)=1; computed by an
 *            incremental scan with a hash table of first appearances
 * Range:     u8 n <= 328, u16 n <= 75470, u32 n <= 100000, u64 n <= 100000,
 *            u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-26)
 * Helpers:   mulmod
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mulmod.h"

typedef struct { uint64_t d, g, r, v; int used; } A373150_slot;

static A373150_slot *A373150_tab = NULL;
static size_t A373150_cap = 0, A373150_cnt = 0;
static uint64_t *A373150_vals = NULL;
static uint64_t A373150_done = 0, A373150_vcap = 0;

static size_t A373150_hash(uint64_t d, uint64_t g, uint64_t r) {
    uint64_t h = d * 0x9E3779B97F4A7C15ULL;
    h ^= (g + 0x7F4A7C15ULL) * 0xC2B2AE3D27D4EB4FULL;
    h ^= (r + 0x1234567ULL) * 0x165667B19E3779F9ULL;
    h ^= h >> 31;
    h *= 0x9E3779B97F4A7C15ULL;
    h ^= h >> 29;
    return (size_t)h;
}

static void A373150_grow(void) {
    size_t ncap = A373150_cap ? A373150_cap * 2 : 1024;
    A373150_slot *nt = (A373150_slot *)calloc(ncap, sizeof(A373150_slot));
    for (size_t i = 0; i < A373150_cap; i++) {
        if (A373150_tab[i].used) {
            size_t h = A373150_hash(A373150_tab[i].d, A373150_tab[i].g, A373150_tab[i].r) & (ncap - 1);
            while (nt[h].used) h = (h + 1) & (ncap - 1);
            nt[h] = A373150_tab[i];
        }
    }
    free(A373150_tab);
    A373150_tab = nt;
    A373150_cap = ncap;
}

static uint64_t A373150_gcd(uint64_t a, uint64_t b) {
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static bool A373150_isprime(uint64_t q) {
    if (q < 2) return false;
    if (q < 4) return true;
    if (q % 2 == 0) return false;
    for (uint64_t d = 3; d * d <= q; d += 2)
        if (q % d == 0) return false;
    return true;
}

/* compute the triple (D, gcd(n,D), A276085(n) mod D) for n >= 2 */
static void A373150_triple(uint64_t N, uint64_t *oD, uint64_t *og, uint64_t *oR) {
    uint64_t m = N;
    uint64_t facs[64], exps[64];
    size_t cnt = 0;
    for (uint64_t d = 2; d * d <= m; d++) {
        if (m % d == 0) {
            uint64_t e = 0;
            while (m % d == 0) { m /= d; e++; }
            facs[cnt] = d; exps[cnt] = e; cnt++;
        }
    }
    if (m > 1) { facs[cnt] = m; exps[cnt] = 1; cnt++; }

    uint64_t D = 0;
    for (size_t i = 0; i < cnt; i++) D += (N / facs[i]) * exps[i];
    *oD = D;
    *og = A373150_gcd(N, D);
    if (D <= 1) { *oR = 0; return; }

    uint64_t A = 0;
    uint64_t prim = 1 % D;
    size_t k = 0;
    for (uint64_t q = 2; k < cnt; q++) {
        if (!A373150_isprime(q)) continue;
        if (q == facs[k]) {
            A = (A + mulmod(exps[k] % D, prim, D)) % D;
            k++;
        }
        prim = mulmod(prim, q % D, D);
    }
    *oR = A;
}

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n;
    if (N > A373150_vcap) {
        uint64_t nc = A373150_vcap ? A373150_vcap : 1024;
        while (nc < N) nc *= 2;
        A373150_vals = (uint64_t *)realloc(A373150_vals, (nc + 1) * sizeof(uint64_t));
        A373150_vcap = nc;
    }
    while (A373150_done < N) {
        uint64_t m = ++A373150_done;
        if (m == 1) {
            A373150_vals[1] = 1;
            A373150_cnt = 1;  /* value 1 reserved for n=1 */
            continue;
        }
        uint64_t d, g, r;
        A373150_triple(m, &d, &g, &r);
        if ((A373150_cnt + 1) * 2 > A373150_cap) A373150_grow();
        size_t h = A373150_hash(d, g, r) & (A373150_cap - 1);
        while (A373150_tab[h].used &&
               !(A373150_tab[h].d == d && A373150_tab[h].g == g && A373150_tab[h].r == r))
            h = (h + 1) & (A373150_cap - 1);
        if (!A373150_tab[h].used) {
            A373150_tab[h].used = 1;
            A373150_tab[h].d = d;
            A373150_tab[h].g = g;
            A373150_tab[h].r = r;
            A373150_tab[h].v = ++A373150_cnt;
        }
        A373150_vals[m] = A373150_tab[h].v;
    }
    return (seq_t)A373150_vals[N];
}
