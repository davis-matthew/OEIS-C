/*
 * A286379  Compound filter ("discard the smallest prime factor" & "signature
 *          for 1-runs in base-2"): a(n) = P(A032742(n), A278222(n)), where
 *          P(n,k) is sequence A000027 used as a pairing function, with a(1) =
 *          1.
 * https://oeis.org/A286379
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; for n > 1, a(n) = (2 + (x+y)^2 - x - 3*y)/2 with x =
 *            A032742(n), y = A278222(n)
 * Range:     u8 n <= 20, u16 n <= 170, u32 n <= 2778, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const unsigned A278222_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

static seq_t A278222_a(idx_t n)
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
        for (k = 0; k < v[i]; k++) result *= (seq_t)A278222_pr[i];
    }
    return result;
}

static seq_t A032742_a(idx_t n)
{
    if (n <= 1)
        return 1;
    uint64_t nn = (uint64_t)n;
    uint64_t spf = nn;
    if ((nn % 2) == 0)
        spf = 2;
    else {
        for (uint64_t d = 3; d <= nn / d; d += 2) {
            if ((nn % d) == 0) {
                spf = d;
                break;
            }
        }
    }
    return (seq_t)(nn / spf);
}

seq_t a(idx_t n)
{
    if (n <= 1)
        return 1;
    seq_t x = A032742_a(n);
    seq_t y = A278222_a(n);
    seq_t s = x + y;
    return s * (s - 1) / 2 + 1 - y;
}
