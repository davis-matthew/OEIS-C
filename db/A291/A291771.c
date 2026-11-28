/*
 * A291771  Filter based on runlengths of 0-digits in base-3 expansion of n:
 *          a(n) = A278222(A291770(n)).
 * https://oeis.org/A291771
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A278222(A291770(n)); A291770(n) has bit k set iff ternary
 *            digit k of n is a non-leading 0
 * Range:     u8 n <= 6560, u16 n <= 59049, u32 n <= 59049, u64 n <= 59049,
 *            u128 n <= 59049, big any n
 * Validated: full, pass, 59049 terms through n = 59049 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const unsigned A291771_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

static seq_t A291771_A278222(idx_t n)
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
        for (k = 0; k < v[i]; k++) result *= (seq_t)A291771_pr[i];
    }
    return result;
}

static idx_t A291771_A291770(idx_t n)
{
    idx_t tmp = n, m = 0;
    unsigned pos = 0;
    while (tmp > 0) {
        idx_t d = tmp % 3;
        tmp /= 3;
        if (d == 0 && tmp > 0 && pos < 64) m |= ((idx_t)1 << pos);
        pos++;
    }
    return m;
}

seq_t a(idx_t n)
{
    return A291771_A278222(A291771_A291770(n));
}
