/*
 * A026360  a(n) = greatest k such that s(k) = n, where s = A026358.
 * https://oeis.org/A026360
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = greatest k such that A026358(k) = n; computed by
 *            simulating A026358 (each value occurs at most twice)
 * Range:     u8 n <= 53, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    long long N = (long long)n;
    long long K = 4 * N + 64;
    for (;;) {
        long long *first = (long long *)calloc((size_t)(K + 2), sizeof(long long));
        long long *last  = (long long *)calloc((size_t)(K + 2), sizeof(long long));
        long long *tgt   = (long long *)calloc((size_t)(K + 2), sizeof(long long));
        long long nm = 1;
        for (long long i = 1; i <= K; i++) {
            long long val;
            if (tgt[i]) {
                val = tgt[i];
                last[val] = i;
            } else {
                while (nm <= K && first[nm]) nm++;
                val = nm;
                first[val] = i;
                last[val] = i;
                long long t = val + 2 * i - 2;
                if (t > i && t <= K && !tgt[t]) tgt[t] = val;
            }
        }
        bool ok = false;
        long long res = 0;
        if (N <= K && first[N]) {
            long long f = first[N];
            long long t = N + 2 * f - 2;
            if (t <= f || t <= K) {
                ok = true;
                res = last[N];
            }
        }
        free(first);
        free(last);
        free(tgt);
        if (ok) return (seq_t)res;
        K *= 2;
    }
}
