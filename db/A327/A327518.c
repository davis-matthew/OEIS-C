/*
 * A327518  Number of factorizations of A302696(n), the n-th number that is 1,
 *          2, or a nonprime number with pairwise coprime prime indices, into
 *          factors > 1 satisfying the same conditions.
 * https://oeis.org/A327518
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of multisets of factors d>1, each in {2} or
 *            nonprime with pairwise coprime prime indices (A302696 terms),
 *            with product A302696(n); computed by search for A302696(n) then
 *            a divisor-lattice knapsack DP
 * Range:     u8 n <= 85, u16 n <= 85, u32 n <= 85, u64 n <= 85, u128 n <= 85,
 *            big any n
 * Validated: partial, pass, 85 terms through n = 85 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static uint64_t fc_pidx(uint64_t p) {
    uint64_t c = 0;
    for (uint64_t q = 2; q <= p; q++) {
        bool pr = true;
        for (uint64_t d = 2; d * d <= q; d++) if (q % d == 0) { pr = false; break; }
        if (pr) c++;
    }
    return c;
}

static uint64_t fc_gcd(uint64_t a, uint64_t b) {
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static bool fc_good(uint64_t x) {
    if (x == 1 || x == 2) return true;
    uint64_t idx[64];
    int cnt = 0;
    uint64_t y = x;
    for (uint64_t p = 2; p * p <= y; p++) {
        while (y % p == 0) {
            y /= p;
            idx[cnt++] = fc_pidx(p);
        }
    }
    if (y > 1) idx[cnt++] = fc_pidx(y);
    if (cnt == 1) return false; /* prime */
    for (int i = 0; i < cnt; i++)
        for (int j = i + 1; j < cnt; j++)
            if (fc_gcd(idx[i], idx[j]) != 1) return false;
    return true;
}

static uint64_t *fc_terms = NULL;
static size_t fc_len = 0, fc_cap = 0;
static uint64_t fc_next = 2;

static uint64_t fc_term(uint64_t n) {
    if (fc_len == 0) {
        fc_cap = 64;
        fc_terms = (uint64_t *)malloc(fc_cap * sizeof(uint64_t));
        fc_terms[fc_len++] = 1;
    }
    while (fc_len < n) {
        if (fc_good(fc_next)) {
            if (fc_len == fc_cap) {
                fc_cap *= 2;
                fc_terms = (uint64_t *)realloc(fc_terms, fc_cap * sizeof(uint64_t));
            }
            fc_terms[fc_len++] = fc_next;
        }
        fc_next++;
    }
    return fc_terms[n - 1];
}

static size_t fc_find(const uint64_t *dv, size_t cnt, uint64_t v) {
    size_t lo = 0, hi = cnt;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (dv[mid] < v) lo = mid + 1; else hi = mid;
    }
    return lo;
}

seq_t a(idx_t n) {
    uint64_t m = fc_term((uint64_t)n);
    if (m == 1) return (seq_t)1;
    size_t cap = 0;
    for (uint64_t i = 1; i * i <= m; i++) if (m % i == 0) cap += 2;
    uint64_t *dv = (uint64_t *)malloc(cap * sizeof(uint64_t));
    size_t cnt = 0;
    for (uint64_t i = 1; i * i <= m; i++) {
        if (m % i == 0) {
            dv[cnt++] = i;
            if (i != m / i) dv[cnt++] = m / i;
        }
    }
    for (size_t i = 1; i < cnt; i++) {
        uint64_t v = dv[i];
        size_t j = i;
        while (j > 0 && dv[j - 1] > v) { dv[j] = dv[j - 1]; j--; }
        dv[j] = v;
    }
    seq_t *f = mem_new(seq_t, cnt);
    f[0] = 1;
    for (size_t k = 1; k < cnt; k++) {
        uint64_t d = dv[k];
        if (!fc_good(d)) continue;
        for (size_t e = k; e < cnt; e++) {
            if (dv[e] % d == 0) {
                size_t q = fc_find(dv, cnt, dv[e] / d);
                f[e] += f[q];
            }
        }
    }
    seq_t res = f[cnt - 1];
    mem_free(f);
    free(dv);
    return res;
}
