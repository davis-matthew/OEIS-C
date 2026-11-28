/*
 * A366261  The least number with the same prime signature as A366260, where
 *          A366260 is Doudna sequence permuted by May code.
 * https://oeis.org/A366261
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A046523(A005940(1+A303767(n))) = A278222(A303767(n)),
 *            where A303767 is the May code
 * Range:     u8 n <= 172, u16 n <= 2783, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const unsigned A366261_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

static uint64_t A366261_may(uint64_t n) {
    uint64_t res = 0;
    while (n > 0) {
        uint64_t p = 1;
        while (p <= n / 2) p <<= 1;
        if (p == n) {
            res += n;
            n -= 1;
        } else {
            res += p;
            n = n - p - 1;
        }
    }
    return res;
}

seq_t a(idx_t n)
{
    int e[72];
    int v[72];
    int i, j, k, cnt = 0;
    for (i = 0; i < 72; i++) e[i] = 0;
    uint64_t m = A366261_may((uint64_t)n);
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
        for (k = 0; k < v[i]; k++) result *= (seq_t)A366261_pr[i];
    }
    return result;
}
