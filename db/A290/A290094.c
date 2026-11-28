/*
 * A290094  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A278222(A289813(i)) = A278222(A289813(j)) and
 *          A278222(A289814(i)) = A278222(A289814(j)) for all i, j >= 0.
 * https://oeis.org/A290094
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = restricted growth transform of the pairs
 *            [A278222(A289813(n)), A278222(A289814(n))]; computed by scanning
 *            n upward with a hash table of first occurrences (A278222 values
 *            are keyed by their prime signature)
 * Range:     u8 n <= 5560, u16 n <= 59049, u32 n <= 59049, u64 n <= 59049,
 *            u128 n <= 59049, big any n
 * Validated: full, pass, 59050 terms through n = 59049 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

typedef struct { uint64_t x, y, id; } A290094_ent;

static A290094_ent *A290094_tab = 0;
static uint64_t A290094_tcap = 0, A290094_tcnt = 0;
static uint64_t *A290094_ids = 0;
static uint64_t A290094_done = 0, A290094_icap = 0;

static uint64_t A290094_sig(uint64_t m, uint64_t seed)
{
    int e[72], v[72];
    int i, j, cnt = 0, idx = 0;
    for (i = 0; i < 72; i++) e[i] = 0;
    while (m > 0) {
        if (m & 1) { e[idx]++; m = (m - 1) / 2; }
        else { m /= 2; idx++; }
    }
    for (i = 0; i < 72; i++) if (e[i] > 0) v[cnt++] = e[i];
    for (i = 1; i < cnt; i++) {
        int t = v[i];
        j = i - 1;
        while (j >= 0 && v[j] < t) { v[j + 1] = v[j]; j--; }
        v[j + 1] = t;
    }
    uint64_t h = seed;
    for (i = 0; i < cnt; i++) {
        h = (h ^ (uint64_t)v[i]) * 1099511628211ULL;
        h ^= h >> 29;
    }
    h = (h ^ (uint64_t)cnt) * 1099511628211ULL;
    h ^= h >> 31;
    return h;
}

static void A290094_grow(void)
{
    uint64_t ncap = A290094_tcap ? A290094_tcap * 2 : 1024;
    A290094_ent *nt = (A290094_ent *)calloc((size_t)ncap, sizeof(A290094_ent));
    for (uint64_t i = 0; i < A290094_tcap; i++) {
        if (A290094_tab[i].id) {
            uint64_t p = (A290094_tab[i].x ^ (A290094_tab[i].y * 0x9E3779B97F4A7C15ULL)) & (ncap - 1);
            while (nt[p].id) p = (p + 1) & (ncap - 1);
            nt[p] = A290094_tab[i];
        }
    }
    free(A290094_tab);
    A290094_tab = nt;
    A290094_tcap = ncap;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N + 1 > A290094_icap) {
        uint64_t nc = (N + 1) * 2;
        A290094_ids = (uint64_t *)realloc(A290094_ids, (size_t)nc * sizeof(uint64_t));
        A290094_icap = nc;
    }
    if (!A290094_tab) A290094_grow();
    while (A290094_done <= N) {
        uint64_t k = A290094_done;
        uint64_t t = k, bo = 0, bt = 0;
        int pos = 0;
        while (t > 0) {
            uint64_t d = t % 3;
            if (d == 1) bo |= (uint64_t)1 << pos;
            else if (d == 2) bt |= (uint64_t)1 << pos;
            t /= 3;
            pos++;
        }
        uint64_t hx = A290094_sig(bo, 1469598103934665603ULL);
        uint64_t hy = A290094_sig(bt, 0x1234567887654321ULL);
        if ((A290094_tcnt + 1) * 2 > A290094_tcap) A290094_grow();
        uint64_t p = (hx ^ (hy * 0x9E3779B97F4A7C15ULL)) & (A290094_tcap - 1);
        while (A290094_tab[p].id && !(A290094_tab[p].x == hx && A290094_tab[p].y == hy))
            p = (p + 1) & (A290094_tcap - 1);
        if (!A290094_tab[p].id) {
            A290094_tcnt++;
            A290094_tab[p].x = hx;
            A290094_tab[p].y = hy;
            A290094_tab[p].id = A290094_tcnt;
        }
        A290094_ids[k] = A290094_tab[p].id;
        A290094_done++;
    }
    return (seq_t)A290094_ids[N];
}
