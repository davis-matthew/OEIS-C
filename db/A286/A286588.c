/*
 * A286588  a(n) = A278222(A246200(n)).
 * https://oeis.org/A286588
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A278222(A246200(n))
 * Range:     u8 n <= 170, u16 n <= 2742, u32 n <= 10921, u64 n <= 10921,
 *            u128 n <= 10921, big any n
 * Validated: full, pass, 10922 terms through n = 10921 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const unsigned A286588_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

static idx_t A286588_A246200(idx_t n)
{
    idx_t m = n * 3;
    if (m == 0) return 0;
    int len = 0, t = 0, i;
    idx_t tmp = m;
    while (tmp) { len++; tmp >>= 1; }
    idx_t rev = 0;
    for (i = 0; i < len; i++) rev = (rev << 1) | ((m >> i) & 1);
    tmp = m;
    while ((tmp & 1) == 0) { t++; tmp >>= 1; }
    rev <<= t;
    return rev / 3;
}

static seq_t A286588_A278222(idx_t n)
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
        for (k = 0; k < v[i]; k++) result *= (seq_t)A286588_pr[i];
    }
    return result;
}

seq_t a(idx_t n)
{
    return A286588_A278222(A286588_A246200(n));
}
