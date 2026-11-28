/*
 * A302795  Restricted growth sequence transform of A278222(A302793(n)).
 * https://oeis.org/A302795
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = restricted growth sequence transform of b(n) =
 *            A278222(A302793(n)): replace each b(k) by the 1-based rank of
 *            its first appearance among b(0..n)
 * Range:     u8 n <= 128, u16 n <= 32768, u32 n <= 42095, u64 n <= 42356,
 *            u128 n <= 39964, big n <= 10700
 * Validated: full, timeout, 10701 terms through n = 10700 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static const unsigned A278222_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

static seq_t A278222_f(idx_t n)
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

static seq_t A193231_f(seq_t n)
{
    seq_t res  = 0;
    seq_t mask = 1;
    seq_t t = n;
    while (t != 0) {
        if ((t & 1) != 0)
            res ^= mask;
        mask = (mask << 1) ^ mask;
        t >>= 1;
    }
    return res;
}

static seq_t A302793_f(idx_t n)
{
    if (n == 0)
        return 0;
    seq_t b = A193231_f((seq_t)(n - 1));
    return A193231_f(b + 1);
}

seq_t a(idx_t n)
{
    seq_t *dist = mem_new(seq_t, (size_t)n + 1);
    size_t d = 0;
    size_t rank = 0;
    idx_t k;
    for (k = 0; k <= n; k++) {
        seq_t g = A302793_f(k);
        seq_t v = A278222_f((idx_t)g);
        size_t j;
        for (j = 0; j < d; j++) {
            if (dist[j] == v) break;
        }
        if (j == d) {
            dist[d++] = v;
        }
        rank = j + 1;
    }
    mem_free(dist);
    return (seq_t)rank;
}
