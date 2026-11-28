/*
 * A049503  a(n) = A005130(n)^2.
 * https://oeis.org/A049503
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A005130(n)^2, where A005130(n) = Product_{k=0..n-1}
 *            (3k+1)!/(n+k)!
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 6, u64 n <= 9, u128 n <= 13,
 *            big any n
 * Validated: full, pass, 67 terms through n = 66 (2026-11-26)
 * Helpers:   ipow_i64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/ipow_i64.h"

static seq_t A005130_a(idx_t n) {
    if (n <= 1) return 1;
    long long nn = (long long)n;
    long long N = 3 * nn - 2;
    long long *spf = (long long *)calloc((size_t)(N + 1), sizeof(long long));
    long long *ex = (long long *)calloc((size_t)(N + 1), sizeof(long long));
    for (long long i = 2; i <= N; i++) {
        if (spf[i] == 0) {
            for (long long j = i; j <= N; j += i)
                if (spf[j] == 0) spf[j] = i;
        }
    }
    for (long long m = 2; m <= N; m++) {
        long long lo1 = (m - 1 + 2) / 3;
        long long c1 = nn - lo1;
        if (c1 < 0) c1 = 0;
        long long lo2 = m - nn;
        if (lo2 < 0) lo2 = 0;
        long long c2 = nn - lo2;
        if (c2 < 0) c2 = 0;
        long long e = c1 - c2;
        if (e == 0) continue;
        long long x = m;
        while (x > 1) {
            long long p = spf[x];
            while (x % p == 0) {
                x /= p;
                ex[p] += e;
            }
        }
    }
    seq_t r = 1;
    for (long long p = 2; p <= N; p++) {
        if (ex[p] > 0) r *= ipow_i64((seq_t)p, ex[p]);
    }
    free(spf);
    free(ex);
    return r;
}

seq_t a(idx_t n) {
    seq_t r = A005130_a(n);
    return r * r;
}
