/*
 * A357389  a(n) is the start of the least run of exactly n consecutive
 *          positive integers with strictly increasing values of A071626, or
 *          -1 if no such run exists.
 * https://oeis.org/A357389
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, hard, more
 * Formula:   a(n) = least k such that A071626(k) < ... < A071626(k+n-1) is a
 *            maximal strictly increasing run (found by sequential scan), or
 *            -1; A071626 computed via Legendre exponents with a prime-count
 *            sieve
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 5, u64 n <= 5, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 5 terms through n = 5 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "../utils/mem.h"

static uint32_t *pc_pi = NULL;   /* prime counting table */
static uint32_t *pc_pr = NULL;   /* primes */
static uint32_t pc_lim = 0;
static uint32_t pc_sm[8192];

static void pc_ensure(uint32_t need)
{
    if (need <= pc_lim) return;
    uint32_t nl = pc_lim * 2;
    if (nl < need) nl = need;
    if (nl < (1u << 20)) nl = (1u << 20);
    free(pc_pi); free(pc_pr);
    uint8_t *comp = (uint8_t *)calloc((size_t)nl + 1, 1);
    pc_pi = (uint32_t *)malloc(((size_t)nl + 1) * sizeof(uint32_t));
    if (!comp || !pc_pi) exit(EXIT_FAILURE);
    uint32_t cnt = 0;
    for (uint32_t i = 2; i <= nl; i++) {
        if (!comp[i]) {
            cnt++;
            if ((uint64_t)i * i <= nl)
                for (uint64_t j = (uint64_t)i * i; j <= nl; j += i) comp[j] = 1;
        }
    }
    pc_pr = (uint32_t *)malloc(((size_t)cnt + 1) * sizeof(uint32_t));
    if (!pc_pr) exit(EXIT_FAILURE);
    uint32_t c = 0;
    pc_pi[0] = 0; pc_pi[1] = 0;
    for (uint32_t i = 2; i <= nl; i++) {
        if (!comp[i]) pc_pr[c++] = i;
        pc_pi[i] = c;
    }
    free(comp);
    pc_lim = nl;
}

/* A071626(m): number of distinct exponents in m! */
static uint32_t pc_val(uint32_t m)
{
    if (m < 2) return 0;
    uint32_t s = (uint32_t)sqrt((double)m);
    while ((uint64_t)s * s > m) s--;
    while ((uint64_t)(s + 1) * (s + 1) <= m) s++;
    uint32_t cnt = 0, nsm = 0, prev = 0;
    uint32_t pcn = pc_pi[s];
    for (uint32_t i = 0; i < pcn; i++) {
        uint32_t p = pc_pr[i], q = m, e = 0;
        while (q) { q /= p; e += q; }
        if (i == 0 || e != prev) { cnt++; pc_sm[nsm++] = e; }
        prev = e;
    }
    uint32_t vmax = m / (s + 1);
    uint32_t hi = m;
    for (uint32_t v = 1; v <= vmax; v++) {
        uint32_t nh = m / (v + 1);
        uint32_t lo = nh > s ? nh : s;
        if (hi > lo && pc_pi[hi] - pc_pi[lo]) cnt++;
        hi = nh;
    }
    for (uint32_t i = 0; i < nsm; i++) {
        uint32_t e = pc_sm[i];
        if (e <= vmax && e >= 1) {
            uint32_t h = m / e, nh = m / (e + 1);
            uint32_t lo = nh > s ? nh : s;
            if (h > lo && pc_pi[h] - pc_pi[lo]) cnt--;
        }
    }
    return cnt;
}

#define PC_MAXRUN 128
#define PC_CAP 12000000u
static uint32_t pc_first[PC_MAXRUN + 1];
static uint32_t pc_m = 0, pc_start = 0, pc_prevv = 0;

seq_t a(idx_t n)
{
    if (n < 1 || n > PC_MAXRUN) return (seq_t)0 - 1;
    if (pc_m == 0) { pc_m = 1; pc_start = 1; pc_ensure(1u << 20); pc_prevv = pc_val(1); }
    while (pc_first[n] == 0 && pc_m < PC_CAP) {
        uint32_t m = pc_m + 1;
        pc_ensure(m);
        uint32_t v = pc_val(m);
        if (v <= pc_prevv) {
            uint32_t L = m - pc_start;
            if (L <= PC_MAXRUN && pc_first[L] == 0) pc_first[L] = pc_start;
            pc_start = m;
        }
        pc_prevv = v;
        pc_m = m;
    }
    if (pc_first[n]) return (seq_t)pc_first[n];
    return (seq_t)0 - 1;
}
