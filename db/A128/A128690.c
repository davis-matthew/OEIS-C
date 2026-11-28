/*
 * A128690  Records in A000118.
 * https://oeis.org/A128690
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000118(A128689(n)), the records of r4(k) = 8*sigma(odd
 *            part of k), times 3 when k is even. Computed with a segmented
 *            sieve of sigma over odd numbers x. Odd positions x have value
 *            8*sigma(x). Even positions can set a record only at 2m with m
 *            odd and m a record of sigma over odd numbers; th...
 * Range:     u8 n <= 9, u16 n <= 51, u32 n <= 392, u64 n <= 392,
 *            u128 n <= 392, big any n
 * Validated: full, pass, 392 terms through n = 392 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

#define SEG 65536

static uint64_t *pr_list = 0;
static size_t pr_cnt = 0;
static uint64_t pr_lim = 0;

static void ensure_primes(uint64_t lim)
{
    if (lim <= pr_lim)
        return;
    uint64_t nl = pr_lim * 2;
    if (nl < lim) nl = lim;
    if (nl < 1024) nl = 1024;
    char *comp = (char *)malloc((size_t)nl + 1);
    memset(comp, 0, (size_t)nl + 1);
    free(pr_list);
    pr_list = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)nl / 2 + 8));
    pr_cnt = 0;
    uint64_t i, j;
    for (i = 3; i <= nl; i += 2) {
        if (!comp[i]) {
            pr_list[pr_cnt++] = i;
            for (j = i * i; j <= nl; j += 2 * i)
                comp[j] = 1;
        }
    }
    free(comp);
    pr_lim = nl;
}

static uint64_t seg_rem[SEG];
static uint64_t seg_sig[SEG];

static void sieve_segment(uint64_t L)
{
    uint64_t hi = L + 2 * (uint64_t)(SEG - 1);
    uint64_t r = 1;
    while (r * r <= hi) r++;
    ensure_primes(r + 1);
    size_t i;
    for (i = 0; i < SEG; i++) {
        seg_rem[i] = L + 2 * (uint64_t)i;
        seg_sig[i] = 1;
    }
    size_t k;
    for (k = 0; k < pr_cnt; k++) {
        uint64_t p = pr_list[k];
        if (p * p > hi)
            break;
        uint64_t start = ((L + p - 1) / p) * p;
        if ((start & 1) == 0)
            start += p;
        uint64_t idx;
        for (idx = (start - L) / 2; idx < SEG; idx += p) {
            uint64_t q = seg_rem[idx] / p;
            uint64_t pk = p, t = 1 + p;
            while (q % p == 0) {
                q /= p;
                pk *= p;
                t += pk;
            }
            seg_rem[idx] = q;
            seg_sig[idx] *= t;
        }
    }
    for (i = 0; i < SEG; i++)
        if (seg_rem[i] > 1)
            seg_sig[i] *= seg_rem[i] + 1;
}

static uint64_t *rec_vals = 0;
static size_t rec_cnt = 0, rec_cap = 0;
static uint64_t *om = 0, *os = 0;   /* odd sigma-records: m, sigma(m) */
static size_t o_cnt = 0, o_cap = 0, even_ptr = 0;
static uint64_t best_odd = 0, R = 0, segL = 1;
static int started = 0;

static void push_rec(uint64_t v)
{
    if (rec_cnt == rec_cap) {
        rec_cap = rec_cap ? rec_cap * 2 : 256;
        rec_vals = (uint64_t *)realloc(rec_vals, sizeof(uint64_t) * rec_cap);
    }
    rec_vals[rec_cnt++] = v;
    R = v;
}

seq_t a(idx_t n)
{
    if (!started) {
        started = 1;
        push_rec(1); /* position 0 */
    }
    while ((idx_t)rec_cnt < n) {
        sieve_segment(segL);
        size_t i;
        for (i = 0; i < SEG; i++) {
            uint64_t x = segL + 2 * (uint64_t)i;
            uint64_t s = seg_sig[i];
            while (even_ptr < o_cnt && 2 * om[even_ptr] < x) {
                uint64_t v = 24 * os[even_ptr];
                if (v > R)
                    push_rec(v);
                even_ptr++;
            }
            if (8 * s > R)
                push_rec(8 * s);
            if (s > best_odd) {
                if (o_cnt == o_cap) {
                    o_cap = o_cap ? o_cap * 2 : 256;
                    om = (uint64_t *)realloc(om, sizeof(uint64_t) * o_cap);
                    os = (uint64_t *)realloc(os, sizeof(uint64_t) * o_cap);
                }
                om[o_cnt] = x;
                os[o_cnt] = s;
                o_cnt++;
                best_odd = s;
            }
        }
        segL += 2 * (uint64_t)SEG;
    }
    return (seq_t)rec_vals[n - 1];
}
