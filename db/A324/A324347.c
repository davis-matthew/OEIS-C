/*
 * A324347  Lexicographically earliest positive sequence such that a(i) = a(j)
 *          => A069010(i) = A069010(j) and A324055(i) = A324055(j), for all i,
 *          j >= 0.
 * https://oeis.org/A324347
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of the pair
 *            [A069010(n), A324055(n)]: a(n) = 1 + index of first occurrence
 *            of that pair among n' = 0..n (computed by scanning)
 * Range:     u8 n <= 91, u16 n <= 919, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static int A324347_runs(idx_t n)
{
    idx_t x = n;
    int runs = 0, prev = 0;
    while (x) {
        int bit = (int)(x & 1);
        if (bit && !prev) runs++;
        prev = bit;
        x >>= 1;
    }
    return runs;
}

static seq_t A324347_defic(idx_t n)
{
    static uint64_t pr[72];
    static int init = 0;
    if (!init) {
        int cnt = 0;
        for (uint64_t c = 2; cnt < 72; ++c) {
            bool ok = true;
            for (int j = 0; j < cnt && pr[j] * pr[j] <= c; ++j)
                if (c % pr[j] == 0) { ok = false; break; }
            if (ok) pr[cnt++] = c;
        }
        init = 1;
    }
    int e[72];
    for (int i = 0; i < 72; ++i) e[i] = 0;
    idx_t k = n;
    int i = 0;
    while (k > 0) {
        if (k & 1) {
            if (i < 72) e[i]++;
            k = (k - 1) / 2;
        } else {
            k /= 2;
            i++;
        }
    }
    seq_t m = 1, sg = 1;
    for (int j = 0; j <= i && j < 72; ++j) {
        if (e[j] == 0) continue;
        seq_t p = (seq_t)pr[j];
        seq_t pw = 1, s = 1;
        for (int t = 0; t < e[j]; ++t) {
            pw *= p;
            s += pw;
        }
        m *= pw;
        sg *= s;
    }
    return (seq_t)2 * m - sg;
}

seq_t a(idx_t n)
{
    static unsigned *av = 0;
    static size_t avcap = 0;
    static idx_t computed = 0;
    static int *kr = 0;
    static seq_t *kd = 0;
    static size_t nd = 0, kcap = 0;

    if (n >= computed) {
        if ((size_t)n + 1 > avcap) {
            size_t nc = avcap ? avcap : 1024;
            while (nc < (size_t)n + 1) nc *= 2;
            unsigned *na = (unsigned *)malloc(nc * sizeof(unsigned));
            for (size_t i = 0; i < (size_t)computed; ++i) na[i] = av[i];
            free(av);
            av = na;
            avcap = nc;
        }
        for (idx_t i = computed; i <= n; ++i) {
            int r = A324347_runs(i);
            seq_t d = A324347_defic(i);
            size_t j;
            for (j = 0; j < nd; ++j)
                if (kr[j] == r && kd[j] == d) break;
            if (j == nd) {
                if (nd + 1 > kcap) {
                    size_t nc = kcap ? kcap * 2 : 1024;
                    int *nr = (int *)malloc(nc * sizeof(int));
                    seq_t *ndd = mem_new(seq_t, nc);
                    for (size_t t = 0; t < nd; ++t) { nr[t] = kr[t]; ndd[t] = kd[t]; }
                    if (kr) { free(kr); mem_free(kd); }
                    kr = nr;
                    kd = ndd;
                    kcap = nc;
                }
                kr[nd] = r;
                kd[nd] = d;
                nd++;
            }
            av[i] = (unsigned)(j + 1);
        }
        computed = n + 1;
    }
    return (seq_t)av[n];
}
