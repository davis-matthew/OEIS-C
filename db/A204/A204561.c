/*
 * A204561  Permanent of the n-th principal submatrix of A204560.
 * https://oeis.org/A204561
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = permanent of the n X n matrix M(i,j) = floor((2i+2j+4)/4)
 *            - floor((i+j+2)/4), 1 <= i,j <= n, computed by Ryser's formula
 *            with Gray-code subset enumeration: perm(M) = (-1)^n * Sum_{S
 *            subset of columns} (-1)^|S| * Prod_i Sum_{j in S} M(i,j)
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 8, u64 n <= 13, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 18 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static int A204561_entry(int i, int j)
{
    int t = i + j + 2;
    return t / 2 - t / 4;
}

seq_t a(idx_t n)
{
    if (n == 0) return 1;
    int N = (int)n;
    seq_t *rs = mem_new(seq_t, N);
    seq_t pos = 0, neg = 0;
    unsigned long long total = 1ULL << N;
    unsigned long long gray = 0;
    int cnt = 0;
    for (unsigned long long k = 1; k < total; k++) {
        int b = 0;
        unsigned long long kk = k;
        while (!(kk & 1ULL)) { kk >>= 1; b++; }
        int col = b + 1;
        gray ^= (1ULL << b);
        bool added = ((gray >> b) & 1ULL) != 0;
        for (int i = 1; i <= N; i++) {
            int v = A204561_entry(i, col);
            if (added) rs[i - 1] += v;
            else rs[i - 1] -= v;
        }
        cnt += added ? 1 : -1;
        seq_t prod = 1;
        for (int i = 0; i < N; i++) prod *= rs[i];
        if (((N - cnt) & 1) == 0) pos += prod;
        else neg += prod;
    }
    seq_t res = pos - neg;
    mem_free(rs);
    return res;
}
