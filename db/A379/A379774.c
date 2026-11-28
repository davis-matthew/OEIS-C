/*
 * A379774  Records in A379772.
 * https://oeis.org/A379774
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th record value of A379772. For k = Prod p_i^E_i,
 *            A379772 counts ordered pairs (d,e), d*e = k, where every prime
 *            of d also divides e, e has a prime that d lacks, and some prime
 *            appears in d to a higher power than in e. By inclusion-exclusion
 *            this count is Prod E_i - Prod (E_i-1) - Prod (...
 * Range:     u8 n <= 53, u16 n <= 171, u32 n <= 171, u64 n <= 171,
 *            u128 n <= 171, big any n
 * Validated: full, pass, 171 terms through n = 171 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef unsigned __int128 a379774_u128;

typedef struct { a379774_u128 k; uint64_t v; } a379774_item;

static const uint32_t a379774_pr[40] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173};

static a379774_item *a379774_it = 0;
static size_t a379774_ni = 0, a379774_ci = 0;
static int a379774_ex[40];

static uint64_t *a379774_rec = 0;
static size_t a379774_nrec = 0;

static uint64_t a379774_val(int w) {
    uint64_t t = 1, t1 = 1, t2 = 1, t3 = 1;
    for (int i = 0; i < w; i++) {
        uint64_t E = (uint64_t)a379774_ex[i];
        t *= E; t1 *= E - 1; t2 *= 1 + E / 2; t3 *= E / 2;
    }
    return t - t1 - t2 + t3;
}

static void a379774_add(a379774_u128 k, uint64_t v) {
    if (a379774_ni == a379774_ci) {
        size_t nc = a379774_ci ? a379774_ci * 2 : 4096;
        a379774_it = (a379774_item *)realloc(a379774_it, nc * sizeof(a379774_item));
        a379774_ci = nc;
    }
    a379774_it[a379774_ni].k = k;
    a379774_it[a379774_ni].v = v;
    a379774_ni++;
}

static void a379774_dfs(int i, a379774_u128 cur, int maxe, a379774_u128 B) {
    /* record the current number (primes 0..i-1 used) */
    if (i >= 2 && a379774_ex[0] >= 3) a379774_add(cur, a379774_val(i));
    if (i >= 40) return;
    a379774_u128 p = a379774_pr[i];
    a379774_u128 c = cur;
    for (int e = 1; e <= maxe; e++) {
        if (c > B / p) break;
        c *= p;
        a379774_ex[i] = e;
        a379774_dfs(i + 1, c, e, B);
    }
}

static int a379774_cmp(const void *x, const void *y) {
    const a379774_item *A = (const a379774_item *)x, *Bv = (const a379774_item *)y;
    if (A->k < Bv->k) return -1;
    if (A->k > Bv->k) return 1;
    return 0;
}

static void a379774_compute(a379774_u128 B) {
    a379774_ni = 0;
    a379774_dfs(0, 1, 200, B);
    qsort(a379774_it, a379774_ni, sizeof(a379774_item), a379774_cmp);
    free(a379774_rec);
    a379774_rec = (uint64_t *)malloc((a379774_ni + 1) * sizeof(uint64_t));
    a379774_nrec = 0;
    uint64_t mx = 0;
    for (size_t j = 0; j < a379774_ni; j++) {
        if (a379774_it[j].v > mx) {
            mx = a379774_it[j].v;
            a379774_rec[a379774_nrec++] = mx;
        }
    }
}

seq_t a(idx_t n) {
    static int lg = 0;
    if (lg == 0) { lg = 40; a379774_compute((a379774_u128)1 << lg); }
    while (a379774_nrec < (size_t)n && lg < 126) {
        lg += 6;
        if (lg > 126) lg = 126;
        a379774_compute((a379774_u128)1 << lg);
    }
    if (a379774_nrec < (size_t)n) return (seq_t)0;
    return (seq_t)a379774_rec[(size_t)n - 1];
}
