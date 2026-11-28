/*
 * A335416  a(n) = numerator of Sum_{k=2..A335138(n)} abs(A309229(n, k))/k.
 * https://oeis.org/A335416
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = numerator of Sum_{k=2..m} |T(n,k)|/k, m = A335138(n) = 1
 *            + #{k in 1..2n : Sum_{j=2..k}|T(n,j)| <= n}, T = A309229
 *            (T(1,k)=1, T(n,1)=n, T(n,k)=T(n-k,k) if n>k, else Sum_{i=0..n-1}
 *            T(n-1,k-i) - Sum_{i=1..n-1} T(n,k-i))
 * Range:     u8 n <= 6, u16 n <= 13, u32 n <= 38, u64 n <= 38, u128 n <= 38,
 *            big any n
 * Validated: partial, pass, 38 terms through n = 38 (2026-11-21)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    long long N = (long long)n;
    long long W = 2 * N + 2;
    long long *T = (long long *)calloc((size_t)((N + 1) * W), sizeof(long long));
    long long r, c, i;
    for (r = 1; r <= N; r++) {
        for (c = 1; c <= 2 * N + 1; c++) {
            long long v;
            if (r == 1) v = 1;
            else if (c == 1) v = r;
            else if (r > c) v = T[(r - c) * W + c];
            else {
                long long s1 = 0, s2 = 0;
                for (i = 0; i < r; i++) s1 += T[(r - 1) * W + (c - i)];
                for (i = 1; i < r; i++) s2 += T[r * W + (c - i)];
                v = s1 - s2;
            }
            T[r * W + c] = v;
        }
    }
    long long cnt = 1;
    long long sum = 0;
    for (c = 2; c <= 2 * N; c++) {
        long long v = T[N * W + c];
        sum += (v < 0 ? -v : v);
        if (sum <= N) cnt++;
        else break;
    }
    long long m = cnt + 1;
    seq_t num = 0, den = 1;
    for (c = 2; c <= m; c++) {
        long long v = T[N * W + c];
        if (v < 0) v = -v;
        num = num * (seq_t)c + (seq_t)v * den;
        den = den * (seq_t)c;
        seq_t g = gcd(num, den);
        if (g > 1) {
            num = num / g;
            den = den / g;
        }
    }
    free(T);
    return num;
}
