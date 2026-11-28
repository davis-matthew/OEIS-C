/*
 * A379773  Numbers that set records in A379772.
 * https://oeis.org/A379773
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th record-setter of A379772. Computed by search:
 *            enumerate A025487 numbers k <= L, with b(k) = prod(e_i) -
 *            prod(e_i-1) - prod(1+floor(e_i/2)) + prod(floor(e_i/2)) over
 *            exponents e_i of k, then sort by k and keep strict records,
 *            doubling L until n records exist
 * Range:     u8 n <= 2, u16 n <= 9, u32 n <= 47, u64 n <= 171, u128 n <= 171,
 *            big any n
 * Validated: full, pass, 171 terms through n = 171 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

static const unsigned A379773_pr[30] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97,101,103,107,109,113};

static seq_t *A379773_ks = NULL;
static uint64_t *A379773_bs = NULL;
static size_t A379773_cnt = 0, A379773_cap = 0;
static int A379773_ex[40];
static seq_t A379773_L;

static seq_t *A379773_rec = NULL;
static size_t A379773_recn = 0;
static bool A379773_exhausted = false;

static void A379773_process(seq_t k, int depth) {
    uint64_t T = 1, Pe1 = 1, Ps1 = 1, Ps = 1;
    for (int i = 0; i < depth; i++) {
        uint64_t e = (uint64_t)A379773_ex[i];
        uint64_t s = e / 2;
        T *= e; Pe1 *= (e - 1); Ps1 *= (1 + s); Ps *= s;
    }
    uint64_t b = (T + Ps) - (Pe1 + Ps1);
    if (b == 0) return;
    if (A379773_cnt == A379773_cap) {
        size_t nc = A379773_cap ? A379773_cap * 2 : 1024;
        A379773_ks = mem_resize(seq_t, A379773_ks, nc);
        A379773_bs = mem_resize(uint64_t, A379773_bs, nc);
        A379773_cap = nc;
    }
    A379773_ks[A379773_cnt] = k;
    A379773_bs[A379773_cnt] = b;
    A379773_cnt++;
}

static void A379773_dfs(int i, int maxe, seq_t cur) {
    unsigned p = A379773_pr[i];
    seq_t c = cur;
    for (int e = 1; e <= maxe; e++) {
        if (c > A379773_L / p) break;
        c *= p;
        A379773_ex[i] = e;
        A379773_process(c, i + 1);
        if (i + 1 < 30) A379773_dfs(i + 1, e, c);
    }
}

static void A379773_msort(size_t *idx, size_t *tmp, size_t n) {
    for (size_t w = 1; w < n; w *= 2) {
        for (size_t lo = 0; lo < n; lo += 2 * w) {
            size_t mid = lo + w < n ? lo + w : n;
            size_t hi = lo + 2 * w < n ? lo + 2 * w : n;
            size_t a1 = lo, b1 = mid, o = lo;
            while (a1 < mid && b1 < hi) {
                if (A379773_ks[idx[b1]] < A379773_ks[idx[a1]]) tmp[o++] = idx[b1++];
                else tmp[o++] = idx[a1++];
            }
            while (a1 < mid) tmp[o++] = idx[a1++];
            while (b1 < hi) tmp[o++] = idx[b1++];
        }
        for (size_t i = 0; i < n; i++) idx[i] = tmp[i];
    }
}

static void A379773_build(void) {
    A379773_cnt = 0;
    A379773_dfs(0, 1000, 1);
    size_t n = A379773_cnt;
    size_t *idx = mem_new(size_t, n + 1);
    size_t *tmp = mem_new(size_t, n + 1);
    for (size_t i = 0; i < n; i++) idx[i] = i;
    A379773_msort(idx, tmp, n);
    mem_free(A379773_rec);
    A379773_rec = mem_new(seq_t, n + 1);
    A379773_recn = 0;
    uint64_t best = 0;
    for (size_t i = 0; i < n; i++) {
        size_t j = idx[i];
        if (A379773_bs[j] > best) {
            best = A379773_bs[j];
            A379773_rec[A379773_recn++] = A379773_ks[j];
        }
    }
    mem_free(idx);
    mem_free(tmp);
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    if (A379773_L == 0) A379773_L = 24;
    while (A379773_recn < (size_t)n && !A379773_exhausted) {
        A379773_build();
        if (A379773_recn >= (size_t)n) break;
        seq_t nl = A379773_L * 4;
        if (nl / 4 != A379773_L || nl <= A379773_L) { A379773_exhausted = true; break; }
        A379773_L = nl;
    }
    if (A379773_recn < (size_t)n) return 0;
    return A379773_rec[n - 1];
}
