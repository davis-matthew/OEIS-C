/*
 * A290091  Filter based on 1-digits of base-3 expansion: a(n) =
 *          A278222(A289813(n)).
 * https://oeis.org/A290091
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A278222(A289813(n)); A289813(0)=0,
 *            A289813(3n)=2*A289813(n), A289813(3n+1)=2*A289813(n)+1,
 *            A289813(3n+2)=2*A289813(n)
 * Range:     u8 n <= 2460, u16 n <= 19683, u32 n <= 19683, u64 n <= 19683,
 *            u128 n <= 19683, big any n
 * Validated: full, pass, 19684 terms through n = 19683 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const unsigned A290091_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

static seq_t A290091_A278222(idx_t n)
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
        for (k = 0; k < v[i]; k++) result *= (seq_t)A290091_pr[i];
    }
    return result;
}

static idx_t A290091_A289813(idx_t n)
{
    int d[48];
    int len = 0, i;
    while (n > 0) {
        d[len++] = (int)(n % 3);
        n /= 3;
    }
    idx_t r = 0;
    for (i = len - 1; i >= 0; i--) {
        r = (r << 1) | (d[i] == 1 ? 1 : 0);
    }
    return r;
}

seq_t a(idx_t n)
{
    return A290091_A278222(A290091_A289813(n));
}
