/*
 * A336394  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A278222(i) = A278222(j) and A331410(i) = A331410(j), for all i,
 *          j >= 1.
 * https://oeis.org/A336394
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = restricted growth sequence transform of [A278222(n),
 *            A331410(n)]; computed by first-occurrence numbering of the pairs
 * Range:     u8 n <= 74, u16 n <= 5624, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   is_pow2, largest_prime_factor, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_pow2.h"
#include "../utils/largest_prime_factor.h"
#include "../utils/mem.h"

static const unsigned A278222_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

static seq_t A278222_a(idx_t n)
{
    int e[72];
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
    int v[72];
    for (i = 0; i < 72; i++) if (e[i] > 0) v[cnt++] = e[i];
    for (i = 1; i < cnt; i++) {
        int x = v[i];
        j = i - 1;
        while (j >= 0 && v[j] < x) { v[j + 1] = v[j]; j--; }
        v[j + 1] = x;
    }
    seq_t result = 1;
    for (i = 0; i < cnt && i < 64; i++) {
        for (k = 0; k < v[i]; k++) result *= (seq_t)A278222_pr[i];
    }
    return result;
}

static seq_t A331410_a(idx_t n)
{
    if (n <= 1) return 0;
    seq_t curr = (seq_t)n;
    seq_t cnt = 0;
    while (!is_pow2(curr)) {
        uint64_t p = largest_prime_factor((uint64_t)curr);
        curr += curr / (seq_t)p;
        ++cnt;
    }
    return cnt;
}

static idx_t *A336394_ids = 0;     /* ids[k], k=1..done */
static seq_t *A336394_X = 0;       /* distinct pairs */
static seq_t *A336394_Y = 0;
static idx_t A336394_cap = 0, A336394_done = 0, A336394_nd = 0;

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (n > A336394_cap) {
        idx_t nc = A336394_cap * 2;
        if (nc < n) nc = n;
        if (nc < 1024) nc = 1024;
        idx_t *ni = (idx_t *)malloc((size_t)(nc + 1) * sizeof(idx_t));
        seq_t *nx = mem_new(seq_t, (size_t)(nc + 1));
        seq_t *ny = mem_new(seq_t, (size_t)(nc + 1));
        idx_t i;
        for (i = 0; i < A336394_done + 1 && A336394_ids; i++) ni[i] = A336394_ids[i];
        for (i = 0; i < A336394_nd; i++) { nx[i] = A336394_X[i]; ny[i] = A336394_Y[i]; }
        if (A336394_ids) { free(A336394_ids); mem_free(A336394_X); mem_free(A336394_Y); }
        A336394_ids = ni; A336394_X = nx; A336394_Y = ny;
        A336394_cap = nc;
    }
    while (A336394_done < n) {
        idx_t k = A336394_done + 1;
        seq_t x = A278222_a(k);
        seq_t y = A331410_a(k);
        idx_t j, found = 0;
        for (j = 0; j < A336394_nd; j++) {
            if (A336394_X[j] == x && A336394_Y[j] == y) { found = j + 1; break; }
        }
        if (!found) {
            A336394_X[A336394_nd] = x;
            A336394_Y[A336394_nd] = y;
            A336394_nd++;
            found = A336394_nd;
        }
        A336394_ids[k] = found;
        A336394_done = k;
    }
    return (seq_t)A336394_ids[n];
}
