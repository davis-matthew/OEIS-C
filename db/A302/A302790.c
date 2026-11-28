/*
 * A302790  Number of runs of consecutive Fermi-Dirac factors of n (the runs
 *          are separated by gaps between indices of factors): a(n) =
 *          A069010(A052331(n)).
 * https://oeis.org/A302790
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A069010(A052331(n)): number of runs of consecutive
 *            indices among the Fermi-Dirac factors of n (computed with a
 *            sieve of numbers p^(2^k))
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    if (n <= 1)
        return (seq_t)0;

    size_t N = (size_t)n;
    unsigned char *comp = (unsigned char *)calloc(N + 1, 1);
    unsigned char *flag = (unsigned char *)calloc(N + 1, 1);
    size_t *rank = (size_t *)calloc(N + 1, sizeof(size_t));

    for (size_t i = 2; i <= N; ++i) {
        if (!comp[i]) {
            if (i <= N / i)
                for (size_t j = i * i; j <= N; j += i)
                    comp[j] = 1;
            size_t v = i;
            for (;;) {
                flag[v] = 1;
                if (v > N / v)
                    break;
                v = v * v;
            }
        }
    }
    size_t cnt = 0;
    for (size_t i = 2; i <= N; ++i) {
        if (flag[i])
            ++cnt;
        rank[i] = cnt;
    }

    unsigned char *bits = (unsigned char *)calloc(cnt + 2, 1);
    size_t minidx = 0, maxidx = 0;
    uint64_t t = (uint64_t)n;
    for (uint64_t p = 2; t > 1; ++p) {
        if (p * p > t)
            p = t;
        if (t % p == 0) {
            unsigned e = 0;
            while (t % p == 0) {
                t /= p;
                ++e;
            }
            uint64_t v = p;
            while (e) {
                if (e & 1U) {
                    size_t idx = rank[v];
                    bits[idx] = 1;
                    if (minidx == 0 || idx < minidx)
                        minidx = idx;
                    if (idx > maxidx)
                        maxidx = idx;
                }
                e >>= 1;
                if (e)
                    v = v * v;
            }
        }
    }

    unsigned long runs = 0;
    int prev = 0;
    if (minidx >= 1) {
        for (size_t i = minidx; i <= maxidx; ++i) {
            int b = bits[i];
            if (b && !prev)
                ++runs;
            prev = b;
        }
    }

    free(comp);
    free(flag);
    free(rank);
    free(bits);
    return (seq_t)runs;
}
