/*
 * A400264  Nonprime numbers k such that A400833(k) has no divisors of the
 *          form p^p, for any prime p.
 * https://oeis.org/A400264
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search over nonprime k with A359550(A400833(k)) = 1, where
 *            A400833(k) = Product_{d|k, d squarefree} A276086(A400173(k/d))
 *            and A400173(m) = Sum_{e|m} A003415(e)*lambda(m/e). The search
 *            covers only prime powers p^e with e >= 2 (the entry says the
 *            sequence appears to be a subsequence of A025475), pl...
 * Range:     u8 n <= 2, u16 n <= 9, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

static int cmp_u64_A400264(const void *x, const void *y)
{
    uint64_t u = *(const uint64_t *)x, w = *(const uint64_t *)y;
    return (u > w) - (u < w);
}

/* A400173(p^e) = Sum_{j=1..e} j*p^(j-1) * (-1)^(e-j), clamped at 0 */
static uint64_t conv_pp_A400264(uint64_t p, unsigned e)
{
    int64_t s = 0;
    int64_t pw = 1;
    for (unsigned j = 1; j <= e; j++) {
        int64_t term = (int64_t)j * pw;
        if ((e - j) & 1u) s -= term; else s += term;
        pw *= (int64_t)p;
    }
    if (s < 0) s = 0;
    return (uint64_t)s;
}

static bool good_A400264(uint64_t p, unsigned e)
{
    static const uint64_t pr[17] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59};
    uint64_t m0 = conv_pp_A400264(p, e);
    uint64_t m1 = conv_pp_A400264(p, e - 1);
    for (int i = 0; i < 17; i++) {
        if (m0 == 0 && m1 == 0) break;
        uint64_t sum = (m0 % pr[i]) + (m1 % pr[i]);
        if (sum >= pr[i]) return false;
        m0 /= pr[i];
        m1 /= pr[i];
    }
    return true;
}

seq_t a(idx_t n)
{
    uint64_t want = (uint64_t)n;
    if (want <= 1) return (seq_t)1;
    uint64_t L = 1000000ULL;
    for (;;) {
        uint64_t S = 1;
        while ((S + 1) * (S + 1) <= L) S++;
        char *comp = (char *)calloc((size_t)S + 1, 1);
        size_t cap = 1024, cnt = 0;
        uint64_t *v = (uint64_t *)malloc(cap * sizeof(uint64_t));
        for (uint64_t p = 2; p <= S; p++) {
            if (comp[p]) continue;
            for (uint64_t q = p * p; q <= S; q += p) comp[q] = 1;
            uint64_t pw = p * p;
            unsigned e = 2;
            for (;;) {
                if (good_A400264(p, e)) {
                    if (cnt == cap) {
                        cap *= 2;
                        v = (uint64_t *)realloc(v, cap * sizeof(uint64_t));
                    }
                    v[cnt++] = pw;
                }
                if (pw > L / p) break;
                pw *= p;
                e++;
            }
        }
        free(comp);
        if (cnt + 1 >= want) {
            qsort(v, cnt, sizeof(uint64_t), cmp_u64_A400264);
            uint64_t r = v[want - 2];
            free(v);
            return (seq_t)r;
        }
        free(v);
        if (L > (1ULL << 56)) return (seq_t)0;
        L *= 4;
    }
}
