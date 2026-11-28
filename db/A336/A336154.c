/*
 * A336154  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A007814(1+i) = A007814(1+j) and A278222(i) = A278222(j), for
 *          all i, j >= 1.
 * https://oeis.org/A336154
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of the pair
 *            [A007814(1+n), A278222(n)]; computed by scanning i = 1..n and
 *            numbering distinct pairs in order of first appearance
 * Range:     u8 n <= 222, u16 n <= 40222, u32 n <= 39178, u64 n <= 39357,
 *            u128 n <= 40505, big n <= 28796
 * Validated: full, timeout, 28796 terms through n = 28796 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static const unsigned A336154_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

static seq_t A336154_A278222(idx_t n)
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
        for (k = 0; k < v[i]; k++) result *= (seq_t)A336154_pr[i];
    }
    return result;
}

static int A336154_A007814(idx_t n)
{
    int c = 0;
    while ((n & 1) == 0) {
        c++;
        n >>= 1;
    }
    return c;
}

seq_t a(idx_t n)
{
    size_t cap = (size_t)n + 1;
    int *ts = mem_new(int, cap);
    seq_t *vs = mem_new(seq_t, cap);
    size_t count = 0;
    seq_t answer = 0;
    for (idx_t i = 1; i <= n; i++) {
        int t = A336154_A007814(i + 1);
        seq_t v = A336154_A278222(i);
        size_t found = 0;
        for (size_t k = 0; k < count; k++) {
            if (ts[k] == t && vs[k] == v) { found = k + 1; break; }
        }
        if (found == 0) {
            ts[count] = t;
            vs[count] = v;
            count++;
            found = count;
        }
        if (i == n) answer = (seq_t)found;
    }
    mem_free(ts);
    mem_free(vs);
    return answer;
}
