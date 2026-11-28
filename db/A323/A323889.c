/*
 * A323889  Lexicographically earliest positive sequence such that a(i) = a(j)
 *          => A002487(i) = A002487(j) and A278222(i) = A278222(j), for all i,
 *          j >= 0.
 * https://oeis.org/A323889
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = restricted growth sequence transform of the pairs
 *            [A002487(n), A278222(n)]; computed by scanning indices 0..n and
 *            numbering distinct pairs in order of first appearance
 * Range:     u8 n <= 822, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static const unsigned A323889_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

static seq_t A002487_a(idx_t n) {
    seq_t x = 0, y = 1;
    int b;
    for (b = 63; b >= 0; b--) {
        if ((n >> b) & 1) {
            x = x + y;
        } else {
            y = x + y;
        }
    }
    return x;
}

static seq_t A278222_a(idx_t n)
{
    int e[72];
    int v[72];
    int i, j, k, cnt = 0;
    for (i = 0; i < 72; i++) e[i] = 0;
    idx_t m = n;
    int idx = 0;
    while (m > 0) {
        if (m & 1) {
            e[idx]++;
            m = (m - 1) / 2;
        } else {
            m /= 2;
            idx++;
        }
    }
    for (i = 0; i < 72; i++) if (e[i] > 0) v[cnt++] = e[i];
    for (i = 1; i < cnt; i++) {
        int x = v[i];
        j = i - 1;
        while (j >= 0 && v[j] < x) { v[j + 1] = v[j]; j--; }
        v[j + 1] = x;
    }
    seq_t result = 1;
    for (i = 0; i < cnt && i < 64; i++) {
        for (k = 0; k < v[i]; k++) result *= (seq_t)A323889_pr[i];
    }
    return result;
}

#define A323889_MAXD 65536

static seq_t A323889_p1[A323889_MAXD];
static seq_t A323889_p2[A323889_MAXD];
static uint32_t *A323889_ids = 0;
static size_t A323889_len = 0, A323889_cap = 0;
static size_t A323889_nd = 0;

seq_t a(idx_t n)
{
    while (A323889_len <= (size_t)n) {
        if (A323889_len == A323889_cap) {
            size_t nc = A323889_cap ? A323889_cap * 2 : 1024;
            if (nc <= (size_t)n) nc = (size_t)n + 1;
            A323889_ids = (uint32_t *)realloc(A323889_ids, nc * sizeof(uint32_t));
            A323889_cap = nc;
        }
        idx_t i = (idx_t)A323889_len;
        seq_t s = A002487_a(i);
        seq_t t = A278222_a(i);
        size_t d;
        bool found = false;
        for (d = 0; d < A323889_nd; d++) {
            if (A323889_p1[d] == s && A323889_p2[d] == t) { found = true; break; }
        }
        if (!found) {
            if (A323889_nd < A323889_MAXD) {
                A323889_p1[A323889_nd] = s;
                A323889_p2[A323889_nd] = t;
            }
            d = A323889_nd++;
        }
        A323889_ids[A323889_len++] = (uint32_t)(d + 1);
    }
    return (seq_t)A323889_ids[n];
}
