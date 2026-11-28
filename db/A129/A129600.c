/*
 * A129600  Array A(i,j) of binary run-length encoded product of i and j, read
 *          by ascending antidiagonals.
 * https://oeis.org/A129600
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(i,j) = A075158(((A075157(i)+1)*(A075157(j)+1)) - 1), read by
 *            antidiagonals (symmetric array)
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 79 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A129600_f157(idx_t n)
{
    static const unsigned pr[] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
                                  73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,
                                  157,163,167,173,179,181,191,193,197,199,211,223,227,229,233,
                                  239,241,251,257,263,269,271,277,281,283,293,307,311};
    int rl[64], rb[64];
    int k = 0;
    idx_t t = n;
    while (t != 0 && k < 64) {
        int bit = (int)(t & 1);
        int len = 0;
        while (t != 0 && (int)(t & 1) == bit) { len++; t >>= 1; }
        rl[k] = len; rb[k] = bit; k++;
    }
    seq_t prod = 1;
    for (int i = 0; i < k; ++i) {
        int e = (i == k - 1 && rb[i] == 1) ? rl[i] : rl[i] - 1;
        for (int j = 0; j < e; ++j) prod *= (seq_t)pr[i];
    }
    return prod - 1;
}

static seq_t A129600_f158(seq_t n)
{
    if (n == 0) return 0;
    seq_t m = n + 1;
    int ex[256];
    unsigned long long ps[256];
    int np = 0;
    unsigned long long d = 2;
    while (m > 1 && np < 256) {
        bool isp = true;
        for (int i = 0; i < np; ++i) {
            if (ps[i] * ps[i] > d) break;
            if (d % ps[i] == 0) { isp = false; break; }
        }
        if (isp) {
            int e = 0;
            while (m % (seq_t)d == 0) { m /= (seq_t)d; e++; }
            ex[np] = e;
            ps[np] = d;
            np++;
        }
        d++;
    }
    int k = np - 1;
    seq_t res = 0;
    for (int i = 0; i < ex[k]; ++i) res = (res << 1) | 1;
    bool zeros = true;
    for (int idx = k - 1; idx >= 0; --idx) {
        int c = ex[idx] + 1;
        for (int j = 0; j < c; ++j) {
            if (zeros) res = res << 1;
            else res = (res << 1) | 1;
        }
        zeros = !zeros;
    }
    return res;
}

seq_t a(idx_t n)
{
    idx_t d = 0;
    idx_t r = n;
    while (r >= d + 1) { r -= d + 1; d++; }
    idx_t i = r, j = d - r;
    seq_t x = A129600_f157(i) + 1;
    seq_t y = A129600_f157(j) + 1;
    return A129600_f158(x * y - 1);
}
