/*
 * A286450  Restricted growth sequence computed for A252750.
 * https://oeis.org/A286450
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence of A252750 (offset 1): terms
 *            of A252750(n), n>=1, are replaced by 1,2,3,... in order of first
 *            appearance; A252750(n) = A003961(A005940(n+1)) - 2*A005940(n+1).
 *            Computed incrementally with a hash table
 * Range:     u8 n <= 28, u16 n <= 466, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/next_prime.h"
#include "../utils/mem.h"

#define RGS_BUCKETS 1000003

static void A252750_val(idx_t n, seq_t *mag, int *neg) {
    idx_t m = n;
    seq_t x = 1, y = 1;
    uint64_t p = 2;
    while (m > 0) {
        if (m & 1) {
            x *= (seq_t)p;
            y *= (seq_t)next_prime(p);
            m = (m - 1) / 2;
        } else {
            m /= 2;
            p = next_prime(p);
        }
    }
    x = x * 2;
    if (y >= x) { *neg = 0; *mag = y - x; }
    else { *neg = 1; *mag = x - y; }
}

static int *rgs_head = NULL;
static int *rgs_next = NULL;
static uint32_t *rgs_res = NULL;
static seq_t *rgs_vals = NULL;
static char *rgs_negs = NULL;
static idx_t rgs_done = 0;
static idx_t rgs_cap = 0;
static uint32_t rgs_distinct = 0;

seq_t a(idx_t n) {
    if (rgs_head == NULL) {
        rgs_head = (int *)calloc(RGS_BUCKETS, sizeof(int));
    }
    if (n > rgs_cap) {
        idx_t nc = rgs_cap ? rgs_cap : 1024;
        while (nc < n) nc *= 2;
        rgs_next = (int *)realloc(rgs_next, (size_t)(nc + 1) * sizeof(int));
        rgs_res = (uint32_t *)realloc(rgs_res, (size_t)(nc + 1) * sizeof(uint32_t));
        rgs_negs = (char *)realloc(rgs_negs, (size_t)(nc + 1));
        if (rgs_vals == NULL) rgs_vals = mem_new(seq_t, nc + 1);
        else rgs_vals = mem_resize(seq_t, rgs_vals, nc + 1);
        rgs_cap = nc;
    }
    while (rgs_done < n) {
        idx_t k = rgs_done + 1;
        seq_t mag;
        int neg;
        A252750_val(k, &mag, &neg);
        long long h = (long long)(mag % (seq_t)RGS_BUCKETS);
        if (h < 0 || h >= RGS_BUCKETS) h = 0;
        int id = rgs_head[h];
        int found = 0;
        while (id != 0) {
            int j = id - 1;
            if (rgs_negs[j] == (char)neg && rgs_vals[j] == mag) { found = j + 1; break; }
            id = rgs_next[j];
        }
        if (!found) {
            int j = (int)rgs_distinct;
            rgs_vals[j] = mag;
            rgs_negs[j] = (char)neg;
            rgs_next[j] = rgs_head[h];
            rgs_head[h] = j + 1;
            rgs_distinct++;
            found = j + 1;
        }
        rgs_res[k] = (uint32_t)found;
        rgs_done = k;
    }
    return (seq_t)rgs_res[n];
}
