/*
 * A286598  a(n) = A278222(A153142(n)).
 * https://oeis.org/A286598
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A278222(A153142(n))
 * Range:     u8 n <= 148, u16 n <= 2394, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const unsigned A286598_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

/* A153142: flip bits from second most significant one down to first zero */
static idx_t A286598_A153142(idx_t n)
{
    if (n == 0) return 0;
    unsigned h = 0;
    idx_t t = n;
    while (t > 1) { t >>= 1; ++h; }
    idx_t res = n;
    for (unsigned i = h; i > 0; --i) {
        idx_t bit = (n >> (i - 1)) & 1;
        res ^= ((idx_t)1 << (i - 1));
        if (bit == 0) break;
    }
    return res;
}

static seq_t A286598_A278222(idx_t n)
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
        for (k = 0; k < v[i]; k++) result *= (seq_t)A286598_pr[i];
    }
    return result;
}

seq_t a(idx_t n)
{
    return A286598_A278222(A286598_A153142(n));
}
