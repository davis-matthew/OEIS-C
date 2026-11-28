/*
 * A286252  Compound filter: a(n) = P(A001511(1+n), A278222(n)), where P(n,k)
 *          is sequence A000027 used as a pairing function.
 * https://oeis.org/A286252
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/2)*(2 + (x+y)^2 - x - 3*y), x = A001511(1+n), y =
 *            A278222(n)
 * Range:     u8 n <= 20, u16 n <= 170, u32 n <= 2778, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const unsigned A286252_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

static seq_t A286252_A001511(idx_t n) {
    seq_t result = 1;
    while ((n & 1) == 0) {
        result++;
        n >>= 1;
    }
    return result;
}

static seq_t A286252_A278222(idx_t n)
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
        for (k = 0; k < v[i]; k++) result *= (seq_t)A286252_pr[i];
    }
    return result;
}

seq_t a(idx_t n)
{
    seq_t x = A286252_A001511(n + 1);
    seq_t y = A286252_A278222(n);
    seq_t s = x + y;
    return (s * s + 2 - x - 3 * y) / 2;
}
