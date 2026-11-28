/*
 * A160707  Convolution square root of the Robbins sequence, A005130, starting
 *          with offset 1.
 * https://oeis.org/A160707
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less
 * Formula:   a(1)=1; a(n) = (A005130(n) - Sum_{k=2..n-1} a(k)*a(n+1-k)) / 2
 *            for n >= 2, so that the self-convolution of (a(1), a(2), ...) is
 *            (A005130(1), A005130(2), ...) = (1, 2, 7, 42, ...)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 9, u64 n <= 10, u128 n <= 10,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 10 (2026-11-21)
 * Helpers:   ipow_i64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/ipow_i64.h"
#include "../utils/mem.h"

static seq_t A160707_robbins(idx_t n) {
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
    if (n <= 1) return 1;
    long long L = (long long)n;
    /* b[m] = a(m+1), m = 0..n-1 */
    seq_t *b = mem_new(seq_t, (size_t)L + 1);
    b[0] = 1;
    for (long long m = 1; m < L; m++) {
        seq_t R = A160707_robbins((idx_t)(m + 1));
        seq_t s = 0;
        for (long long i = 1; i < m; i++) s += b[i] * b[m - i];
        if (s > R) b[m] = 0;
        else b[m] = (R - s) / 2;
    }
    seq_t res = b[L - 1];
    mem_free(b);
    return res;
}
