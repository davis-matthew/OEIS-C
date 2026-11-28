/*
 * A286631  a(n) = A278222(A254104(n)).
 * https://oeis.org/A286631
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A278222(A254104(n)); A254104(0)=0,
 *            A254104(3n)=1+2*A254104(2n-1), A254104(3n+1)=1+2*A254104(2n),
 *            A254104(3n+2)=2*A254104(n+1)
 * Range:     u8 n <= 59, u16 n <= 1041, u32 n <= 9842, u64 n <= 9842,
 *            u128 n <= 9842, big any n
 * Validated: full, pass, 9843 terms through n = 9842 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const unsigned A286631_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

static idx_t A286631_A254104(idx_t n)
{
    if (n == 0) return 0;
    idx_t k = n / 3;
    idx_t t;
    switch (n % 3) {
    case 0:
        t = A286631_A254104(2 * k - 1);
        return 2 * t + 1;
    case 1:
        t = A286631_A254104(2 * k);
        return 2 * t + 1;
    default:
        t = A286631_A254104(k + 1);
        return 2 * t;
    }
}

static seq_t A286631_A278222(idx_t n)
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
        for (k = 0; k < v[i]; k++) result *= (seq_t)A286631_pr[i];
    }
    return result;
}

seq_t a(idx_t n)
{
    return A286631_A278222(A286631_A254104(n));
}
