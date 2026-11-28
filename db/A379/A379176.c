/*
 * A379176  Inverse permutation to A379175.
 * https://oeis.org/A379176
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = position of n in A379175: with t = A184617(n) = (n XOR
 *            3n)/2 (a fibbinary number) and r its Zeckendorf value
 *            (A003714(r) = t), a(n) = sum_{j<r} max(1, 2^(A007895(j)-1)) +
 *            rank of n within row r, where the rank is read from the bits of
 *            (n+t)/2 at the non-top set bits of t
 * Range:     u8 n <= 170, u16 n <= 10922, u32 n <= 10922, u64 n <= 10922,
 *            u128 n <= 10922, big any n
 * Validated: full, pass, 10923 terms through n = 10922 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A379176_zcount(uint64_t r)
{
    uint64_t f[92];
    int cnt = 2, i, k = 0;
    f[0] = 1;
    f[1] = 2;
    while (cnt < 92 && f[cnt - 1] <= r) {
        f[cnt] = f[cnt - 1] + f[cnt - 2];
        cnt++;
    }
    for (i = cnt - 1; i >= 0; i--) {
        if (f[i] <= r) {
            r -= f[i];
            k++;
        }
    }
    return k;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    uint64_t t = (m ^ (m * 3)) / 2;
    uint64_t subset, p = 0;
    uint64_t f[92];
    uint64_t r = 0, rp, cum = 0;
    int i, top = -1, k = 0;

    f[0] = 1;
    f[1] = 2;
    for (i = 2; i < 92; i++) f[i] = f[i - 1] + f[i - 2];

    for (i = 0; i < 64; i++) {
        if ((t >> i) & 1) {
            r += f[i];
            top = i;
        }
    }
    if (top < 0) return (seq_t)0;

    for (rp = 0; rp < r; rp++) {
        int c = A379176_zcount(rp);
        cum += (c == 0) ? 1 : ((uint64_t)1 << (c - 1));
    }

    subset = (m + t) / 2;
    for (i = 0; i < top; i++) {
        if ((t >> i) & 1) {
            if ((subset >> i) & 1) p |= ((uint64_t)1 << k);
            k++;
        }
    }
    return (seq_t)(cum + p);
}
