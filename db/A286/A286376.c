/*
 * A286376  a(n) = A278222(A277699(n)).
 * https://oeis.org/A286376
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A278222(A277699(n)); A277699(n) = carryless product of n
 *            and A065621(n), A278222(m) = least number with the same prime
 *            signature as A005940(m+1)
 * Range:     u8 n <= 18, u16 n <= 162, u32 n <= 2698, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const unsigned A286376_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

static uint64_t A286376_A277699(uint64_t n)
{
    uint64_t low = n & (~n + 1);
    uint64_t r = n ^ ((n - low) << 1);
    uint64_t result = 0;
    uint64_t j = n;
    while (j) {
        if (j & 1)
            result ^= r;
        r <<= 1;
        j >>= 1;
    }
    return result;
}

static seq_t A286376_A278222(uint64_t n)
{
    int e[72];
    int v[72];
    int i, j, k, cnt = 0;
    for (i = 0; i < 72; i++) e[i] = 0;
    uint64_t m = n;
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
        for (k = 0; k < v[i]; k++) result *= (seq_t)A286376_pr[i];
    }
    return result;
}

seq_t a(idx_t n)
{
    return A286376_A278222(A286376_A277699((uint64_t)n));
}
