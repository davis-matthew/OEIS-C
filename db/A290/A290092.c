/*
 * A290092  Filter based on 2-digits of base-3 expansion: a(n) =
 *          A278222(A289814(n)).
 * https://oeis.org/A290092
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A278222(A289814(n)); A289814(n) = binary number whose
 *            i-th bit is 1 iff the i-th ternary digit of n is 2
 * Range:     u8 n <= 4921, u16 n <= 19683, u32 n <= 19683, u64 n <= 19683,
 *            u128 n <= 19683, big any n
 * Validated: full, pass, 19684 terms through n = 19683 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const unsigned A290092_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

static idx_t A290092_A289814(idx_t n)
{
    idx_t res = 0;
    int pos = 0;
    while (n > 0) {
        if (n % 3 == 2) res |= ((idx_t)1 << pos);
        n /= 3;
        pos++;
    }
    return res;
}

static seq_t A290092_A278222(idx_t n)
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
        for (k = 0; k < v[i]; k++) result *= (seq_t)A290092_pr[i];
    }
    return result;
}

seq_t a(idx_t n)
{
    return A290092_A278222(A290092_A289814(n));
}
