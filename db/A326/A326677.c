/*
 * A326677  Numbers with a record number of divisors, counted with
 *          multiplicity (A169594).
 * https://oeis.org/A326677
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search, not a closed formula. Enumerate the products of
 *            primorials (A025487) up to a bound B, each with exponents
 *            e1>=e2>=...; compute A169594(m) = 1 + sum_{k>=1} (prod_i
 *            (floor(e_i/k)+1) - 1); sort by value and keep the record
 *            setters. Raise B until there are enough records, or until B
 *            reaches t...
 * Range:     u8 n <= 16, u16 n <= 42, u32 n <= 103, u64 n <= 248,
 *            u128 n <= 362, big any n
 * Validated: full, pass, 362 terms through n = 362 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static uint64_t R_p[64];
static int R_e[64];
static seq_t R_B;
static int R_mode;
static size_t R_n;
static seq_t *R_v;
static unsigned long long *R_f;

static seq_t *R_recs = 0;
static size_t R_nrec = 0;

static void R_visit(int depth, seq_t x)
{
    unsigned long long total = 1;
    int maxe = depth > 0 ? R_e[0] : 0;
    for (int k = 1; k <= maxe; ++k) {
        unsigned long long prod = 1;
        for (int i = 0; i < depth; ++i) prod *= (unsigned long long)(R_e[i] / k + 1);
        total += prod - 1;
    }
    if (R_mode == 1) {
        R_v[R_n] = x;
        R_f[R_n] = total;
    }
    ++R_n;
}

static void R_dfs(int depth, int maxe, seq_t x)
{
    R_visit(depth, x);
    if (depth >= 60) return;
    seq_t y = x;
    for (int e = 1; e <= maxe; ++e) {
        if (y > R_B / (seq_t)R_p[depth]) break;
        y *= (seq_t)R_p[depth];
        R_e[depth] = e;
        R_dfs(depth + 1, e, y);
    }
}

static void R_init_primes(void)
{
    size_t c = 0;
    uint64_t q = 2;
    while (c < 64) {
        int ok = 1;
        for (uint64_t d = 2; d * d <= q; ++d)
            if (q % d == 0) { ok = 0; break; }
        if (ok) R_p[c++] = q;
        ++q;
    }
}

static void R_build(size_t want)
{
    R_init_primes();
    seq_t B = 16;
    int atmax = 0;
    for (;;) {
        R_B = B;
        R_mode = 0; R_n = 0;
        R_dfs(0, 400, (seq_t)1);
        size_t N = R_n;
        R_v = mem_new(seq_t, N);
        R_f = mem_new(unsigned long long, N);
        unsigned *idx = mem_new(unsigned, N);
        R_mode = 1; R_n = 0;
        R_dfs(0, 400, (seq_t)1);
        for (size_t i = 0; i < N; ++i) idx[i] = (unsigned)i;
        size_t gap = 1;
        while (gap < N / 3) gap = gap * 3 + 1;
        for (;;) {
            for (size_t i = gap; i < N; ++i) {
                unsigned t = idx[i];
                size_t j = i;
                while (j >= gap && R_v[t] < R_v[idx[j - gap]]) {
                    idx[j] = idx[j - gap];
                    j -= gap;
                }
                idx[j] = t;
            }
            if (gap == 1) break;
            gap = (gap - 1) / 3;
        }
        size_t cnt = 0;
        unsigned long long best = 0;
        for (size_t i = 0; i < N; ++i)
            if (R_f[idx[i]] > best) { best = R_f[idx[i]]; ++cnt; }
        int enough = cnt >= want;
        if (enough || atmax) {
            if (R_recs) mem_free(R_recs);
            R_recs = mem_new(seq_t, cnt + 1);
            R_nrec = 0;
            best = 0;
            for (size_t i = 0; i < N; ++i)
                if (R_f[idx[i]] > best) { best = R_f[idx[i]]; R_recs[R_nrec++] = R_v[idx[i]]; }
        }
        mem_free(idx);
        mem_free(R_f);
        mem_free(R_v);
        if (enough || atmax) return;
        seq_t nB = B * 10;
        if (nB / 10 != B || nB < B) {
            /* overflow (native types only): use the maximum representable value */
            nB = (seq_t)0 - 1;
            atmax = 1;
        }
        B = nB;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if ((size_t)n > R_nrec) {
        size_t want = (size_t)n;
        if (want < 64) want = 64;
        R_build(want);
        if ((size_t)n > R_nrec) R_build((size_t)n);
    }
    if ((size_t)n > R_nrec) return (seq_t)0;
    return R_recs[n - 1];
}
