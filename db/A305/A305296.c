/*
 * A305296  Restricted growth sequence transform of A305295(n), formed from
 *          1-digits in ternary representation of A245612(n).
 * https://oeis.org/A305296
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = RGS transform of A305295(n), where A305295(n) = sum of
 *            3^i over the positions i at which A245612(n) has ternary digit
 *            1. Computed by taking the keys for 0..n and labelling distinct
 *            keys in order of first appearance
 * Range:     u8 n <= 16, u16 n <= 128, u32 n <= 4120, u64 n <= 40556,
 *            u128 n <= 33449, big n <= 13109
 * Validated: full, timeout, 13110 terms through n = 13109 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static uint32_t A305296_pr[70];
static bool A305296_init = false;

static uint32_t A305296_prime(int k)
{
    uint32_t cnt = 0, c = 1;
    while (cnt < (uint32_t)k) {
        ++c;
        bool ok = true;
        for (uint32_t d = 2; d * d <= c; ++d) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) ++cnt;
    }
    return c;
}

static seq_t A245612_a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    if (!A305296_init) {
        for (int i = 1; i <= 66; ++i) A305296_pr[i] = A305296_prime(i);
        A305296_init = true;
    }
    int r = 0;
    idx_t prev = 0, bitpos = 1, tmp = n;
    seq_t prod = (seq_t)1;
    while (tmp) {
        if (tmp & 1) {
            ++r;
            idx_t e = bitpos - prev - 1;
            seq_t base = (seq_t)A305296_pr[r + 1];
            for (idx_t k = 0; k < e; ++k) prod = prod * base;
            prev = bitpos;
        }
        ++bitpos;
        tmp >>= 1;
    }
    prod = prod * (seq_t)A305296_pr[r + 1];
    return (prod + (seq_t)1) / (seq_t)2;
}

static seq_t A305296_key(idx_t m)
{
    seq_t x = A245612_a(m);
    seq_t key = (seq_t)0, pw = (seq_t)1;
    while (x > (seq_t)0) {
        seq_t d = x % 3;
        if (d == (seq_t)1) key += pw;
        x /= 3;
        pw *= 3;
    }
    return key;
}

static const seq_t *A305296_keys = 0;

static int A305296_cmp(const void *pa, const void *pb)
{
    idx_t i = *(const idx_t *)pa, j = *(const idx_t *)pb;
    if (A305296_keys[i] < A305296_keys[j]) return -1;
    if (A305296_keys[j] < A305296_keys[i]) return 1;
    if (i < j) return -1;
    if (i > j) return 1;
    return 0;
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n + 1;
    seq_t *keys = mem_new(seq_t, N);
    for (size_t i = 0; i < N; ++i) keys[i] = A305296_key((idx_t)i);

    idx_t *ord = (idx_t *)malloc(N * sizeof(idx_t));
    idx_t *grp = (idx_t *)malloc(N * sizeof(idx_t));
    idx_t *lab = (idx_t *)malloc(N * sizeof(idx_t));
    for (size_t i = 0; i < N; ++i) ord[i] = (idx_t)i;

    A305296_keys = keys;
    qsort(ord, N, sizeof(idx_t), A305296_cmp);
    A305296_keys = 0;

    idx_t rep = ord[0];
    grp[ord[0]] = rep;
    for (size_t k = 1; k < N; ++k) {
        if (keys[ord[k]] == keys[ord[k - 1]]) {
            grp[ord[k]] = rep;
        } else {
            rep = ord[k];
            grp[ord[k]] = rep;
        }
    }

    idx_t cnt = 0;
    for (size_t i = 0; i < N; ++i) {
        if (grp[i] == (idx_t)i) {
            ++cnt;
            lab[i] = cnt;
        } else {
            lab[i] = lab[grp[i]];
        }
    }
    idx_t res = lab[N - 1];

    free(ord);
    free(grp);
    free(lab);
    mem_free(keys);
    return (seq_t)res;
}
