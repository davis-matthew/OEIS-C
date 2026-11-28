/*
 * A173702  Partial sums of prime numbers of measurement A002049.
 * https://oeis.org/A173702
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..n} A002049(i), A002049(i) = Sum_{k=1..i}
 *            A002048(k); A002048 built by a sieve (least number above
 *            previous not a sum of two or more consecutive earlier terms)
 * Range:     u8 n <= 9, u16 n <= 55, u32 n <= 2015, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *A173702_T = 0;
static idx_t A173702_cnt = 0;

static void A173702_build(idx_t N) {
    uint64_t L = (uint64_t)N * 16 + 64;
    for (;;) {
        unsigned char *mark = (unsigned char *)calloc((size_t)(L + 1), 1);
        uint64_t *t = (uint64_t *)malloc((size_t)N * sizeof(uint64_t));
        idx_t k = 0;
        uint64_t c = 1;
        int ok = 1;
        while (k < N) {
            if (c > L) { ok = 0; break; }
            if (!mark[c]) {
                long long j;
                uint64_t s = c;
                t[k++] = c;
                for (j = (long long)k - 2; j >= 0; j--) {
                    s += t[j];
                    if (s > L) break;
                    mark[s] = 1;
                }
            }
            c++;
        }
        free(mark);
        if (ok) {
            free(A173702_T);
            A173702_T = t;
            A173702_cnt = N;
            return;
        }
        free(t);
        L *= 2;
    }
}

seq_t a(idx_t n) {
    seq_t s = 0, tot = 0;
    idx_t i;
    if (n > A173702_cnt) {
        idx_t N = n;
        if (N < 2 * A173702_cnt) N = 2 * A173702_cnt;
        if (N < 64) N = 64;
        A173702_build(N);
    }
    for (i = 0; i < n; i++) {
        s += (seq_t)A173702_T[i];
        tot += s;
    }
    return tot;
}
