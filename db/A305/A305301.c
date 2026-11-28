/*
 * A305301  Restricted growth sequence transform of A278222(A304760(n)),
 *          constructed from runlengths of 1-digits in base-3 representation
 *          of A254103(n).
 * https://oeis.org/A305301
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = restricted growth transform of f(n) =
 *            A278222(A304760(n)): a(n) = 1 + (number of distinct values among
 *            f(0..n-1) before first occurrence of f(n)), computed by scanning
 *            and numbering distinct values in order of first appearance
 * Range:     u8 n <= 831, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static const unsigned A305301_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

static uint64_t A305301_A254103(uint64_t n)
{
    int top = 63;
    uint64_t r = 0;
    if (n == 0) return 0;
    while (!((n >> top) & 1)) top--;
    for (int b = top; b >= 0; b--) {
        if ((n >> b) & 1) r = (3 * (1 + r)) / 2;
        else r = 3 * r - 1;
    }
    return r;
}

static uint64_t A305301_A289813(uint64_t x)
{
    uint64_t res = 0;
    int pos = 0;
    while (x > 0) {
        if (x % 3 == 1) res |= ((uint64_t)1 << pos);
        x /= 3;
        pos++;
    }
    return res;
}

static seq_t A305301_A278222(uint64_t m)
{
    int e[72], v[72];
    int i, j, k, cnt = 0, idx = 0;
    for (i = 0; i < 72; i++) e[i] = 0;
    while (m > 0) {
        if (m & 1) { e[idx]++; m = (m - 1) / 2; }
        else { m /= 2; idx++; }
    }
    for (i = 0; i < 72; i++) if (e[i] > 0) v[cnt++] = e[i];
    for (i = 1; i < cnt; i++) {
        int x = v[i];
        j = i - 1;
        while (j >= 0 && v[j] < x) { v[j + 1] = v[j]; j--; }
        v[j + 1] = x;
    }
    seq_t result = 1;
    for (i = 0; i < cnt && i < 64; i++)
        for (k = 0; k < v[i]; k++) result *= (seq_t)A305301_pr[i];
    return result;
}

seq_t a(idx_t n)
{
    static uint32_t *ids = NULL;
    static size_t idcap = 0, done = 0;
    static seq_t *vals = NULL;
    static size_t nv = 0, vcap = 0;

    size_t N = (size_t)n;
    if (N >= idcap) {
        size_t nc = idcap ? idcap : 64;
        while (nc <= N) nc <<= 1;
        uint32_t *ni = (uint32_t *)realloc(ids, nc * sizeof(uint32_t));
        if (!ni) abort();
        ids = ni;
        idcap = nc;
    }
    while (done <= N) {
        seq_t f = A305301_A278222(A305301_A289813(A305301_A254103((uint64_t)done)));
        size_t j;
        for (j = 0; j < nv; j++) if (vals[j] == f) break;
        if (j == nv) {
            if (nv >= vcap) {
                size_t nc = vcap ? vcap << 1 : 64;
                vals = mem_resize(seq_t, vals, nc);
                vcap = nc;
            }
            vals[nv++] = f;
        }
        ids[done] = (uint32_t)(j + 1);
        done++;
    }
    return (seq_t)ids[N];
}
