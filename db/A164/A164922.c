/*
 * A164922  Those positive integers that occur at least once as a sum of any
 *          two distinct terms of sequence A164921.
 * https://oeis.org/A164922
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th positive integer that is a sum of two distinct terms
 *            of A164921; computed by generating A164921 (greedy, coprime to
 *            all pairwise sums) and marking pair sums with a doubling bound
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    uint64_t X = 64 + 4 * (uint64_t)n;
    for (;;) {
        uint64_t L = 2 * X + 2;
        uint32_t *spf = (uint32_t *)malloc((L + 1) * sizeof(uint32_t));
        bool *bad = (bool *)calloc(L + 1, sizeof(bool));
        bool *mark = (bool *)calloc(X + 1, sizeof(bool));
        uint64_t *t = (uint64_t *)malloc((X + 2) * sizeof(uint64_t));
        for (uint64_t i = 0; i <= L; ++i) spf[i] = (uint32_t)i;
        for (uint64_t i = 2; i * i <= L; ++i)
            if (spf[i] == i)
                for (uint64_t j = i * i; j <= L; j += i)
                    if (spf[j] == j) spf[j] = (uint32_t)i;

        size_t m = 2;
        t[0] = 0; t[1] = 1;
        for (;;) {
            uint64_t c = t[m - 1] + 1;
            for (;; ++c) {
                if (c > X) break;
                uint64_t v = c;
                bool ok = true;
                while (v > 1) {
                    uint32_t p = spf[v];
                    if (bad[p]) { ok = false; break; }
                    while (v % p == 0) v /= p;
                }
                if (ok) break;
            }
            if (c > X) break;
            for (size_t i = 0; i < m; ++i) {
                uint64_t v = c + t[i];
                while (v > 1) {
                    uint32_t p = spf[v];
                    bad[p] = true;
                    while (v % p == 0) v /= p;
                }
            }
            t[m++] = c;
        }
        for (size_t i = 0; i < m; ++i)
            for (size_t j = i + 1; j < m; ++j) {
                uint64_t s = t[i] + t[j];
                if (s > X) break;
                if (s >= 1) mark[s] = true;
            }
        uint64_t cnt = 0, res = 0;
        for (uint64_t v = 1; v <= X; ++v)
            if (mark[v] && ++cnt == (uint64_t)n) { res = v; break; }
        free(spf); free(bad); free(mark); free(t);
        if (res) return (seq_t)res;
        X *= 2;
    }
}
