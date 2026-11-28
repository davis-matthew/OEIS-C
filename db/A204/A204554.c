/*
 * A204554  Permanent of the n-th principal submatrix of A204553.
 * https://oeis.org/A204554
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = permanent of the n X n matrix M(i,j) = floor((i+j+1)/2) -
 *            floor((i+j+2)/4), 1 <= i,j <= n (the entries of A204553).
 *            Computed with Ryser's formula over a Gray code
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 9, u64 n <= 14, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 18 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static long long A204554_entry(long long i, long long j)
{
    long long s = i + j;
    return (s + 1) / 2 - (s + 1) / 4;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 1;
    int N = (int)n;
    long long sums[64];
    long long M[64][64];
    for (int i = 0; i < N; i++) {
        sums[i] = 0;
        for (int j = 0; j < N; j++)
            M[j][i] = A204554_entry(i + 1, j + 1); /* M[col][row] */
    }
    seq_t pos = 0, neg = 0;
    uint64_t total = (uint64_t)1 << N;
    uint64_t gray = 0;
    int cnt = 0;
    for (uint64_t k = 1; k < total; k++) {
        int g = 0;
        uint64_t t = k;
        while (!(t & 1)) { t >>= 1; g++; }
        gray ^= ((uint64_t)1 << g);
        int add = (gray >> g) & 1;
        if (add) {
            cnt++;
            for (int i = 0; i < N; i++) sums[i] += M[g][i];
        } else {
            cnt--;
            for (int i = 0; i < N; i++) sums[i] -= M[g][i];
        }
        seq_t prod = 1;
        for (int i = 0; i < N; i++) {
            if (sums[i] == 0) { prod = 0; break; }
            prod = prod * (seq_t)sums[i];
        }
        if (((N - cnt) & 1) == 0)
            pos += prod;
        else
            neg += prod;
    }
    return pos - neg;
}
