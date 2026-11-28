/*
 * A351452  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A006530(i) = A006530(j) and A278222(i) = A278222(j) for all i,
 *          j >= 1.
 * https://oeis.org/A351452
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of the pair
 *            [A006530(n), A278222(n)]; computed by scanning and numbering
 *            first occurrences of each pair
 * Range:     u8 n <= 255, u16 n <= 65535, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t A351452_gpf(idx_t n)
{
    if (n == 1)
        return 1;
    seq_t gpf = 1;
    seq_t m = (seq_t)n;
    while (m % 2 == 0) {
        gpf = 2;
        m = m / 2;
    }
    for (seq_t i = 3; i * i <= m; i += 2) {
        while (m % i == 0) {
            gpf = i;
            m = m / i;
        }
    }
    if (m > 1)
        gpf = m;
    return gpf;
}

static const unsigned A351452_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

static seq_t A351452_sig(idx_t n)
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
        for (k = 0; k < v[i]; k++) result *= (seq_t)A351452_pr[i];
    }
    return result;
}

static seq_t *A351452_dg = 0;
static seq_t *A351452_ds = 0;
static idx_t *A351452_rg = 0;
static idx_t A351452_cap = 0;
static idx_t A351452_done = 0;
static idx_t A351452_nd = 0;

seq_t a(idx_t n)
{
    if (n > A351452_done) {
        if (n + 1 > A351452_cap) {
            idx_t nc = n + 1;
            if (nc < 1024) nc = 1024;
            if (nc < 2 * A351452_cap) nc = 2 * A351452_cap;
            if (!A351452_dg) {
                A351452_dg = mem_new(seq_t, nc);
                A351452_ds = mem_new(seq_t, nc);
                A351452_rg = mem_new(idx_t, nc);
            } else {
                A351452_dg = mem_resize(seq_t, A351452_dg, nc);
                A351452_ds = mem_resize(seq_t, A351452_ds, nc);
                A351452_rg = mem_resize(idx_t, A351452_rg, nc);
            }
            A351452_cap = nc;
        }
        for (idx_t i = A351452_done + 1; i <= n; i++) {
            seq_t g = A351452_gpf(i);
            seq_t s = A351452_sig(i);
            idx_t found = 0;
            for (idx_t j = 0; j < A351452_nd; j++) {
                if (A351452_dg[j] == g && A351452_ds[j] == s) {
                    found = j + 1;
                    break;
                }
            }
            if (!found) {
                A351452_dg[A351452_nd] = g;
                A351452_ds[A351452_nd] = s;
                A351452_nd++;
                found = A351452_nd;
            }
            A351452_rg[i] = found;
        }
        A351452_done = n;
    }
    return (seq_t)A351452_rg[n];
}
