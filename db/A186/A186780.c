/*
 * A186780  Solutions n of equation A064380(n)-A000010(n)=4 in integers n>=2.
 * https://oeis.org/A186780
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th integer m>=2 with A064380(m) - A000010(m) = 4;
 *            computed by search over m, counting A064380 via valuation tuples
 *            and inclusion-exclusion
 * Range:     u8 n <= 13, u16 n <= 250, u32 n <= 250, u64 n <= 250,
 *            u128 n <= 250, big any n
 * Validated: full, pass, 250 terms through n = 250 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static idx_t cop_cnt(const idx_t *pr, int pc, int i, idx_t B)
{
    if (B == 0) return 0;
    if (i == pc) return B;
    return cop_cnt(pr, pc, i + 1, B) - cop_cnt(pr, pc, i + 1, B / pr[i]);
}

static idx_t val_rec(const idx_t *pr, const idx_t *ex, int pc, int i, idx_t B)
{
    if (B == 0) return 0;
    if (i == pc) return cop_cnt(pr, pc, 0, B);
    idx_t total = 0;
    idx_t p = pr[i];
    idx_t pk = 1;
    idx_t f = 0;
    for (;;) {
        if ((f & ex[i]) == 0) total += val_rec(pr, ex, pc, i + 1, B / pk);
        if (pk > B / p) break;
        pk *= p;
        f++;
    }
    return total;
}

static bool A186780_test(idx_t n)
{
    idx_t pr[24], ex[24];
    int pc = 0;
    idx_t t = n, phi = 1;
    for (idx_t d = 2; d <= t / d; d++) {
        if (t % d == 0) {
            idx_t e = 0;
            phi *= (d - 1);
            t /= d;
            e = 1;
            while (t % d == 0) { t /= d; e++; phi *= d; }
            pr[pc] = d; ex[pc] = e; pc++;
        }
    }
    if (t > 1) { pr[pc] = t; ex[pc] = 1; pc++; phi *= (t - 1); }
    idx_t cnt = val_rec(pr, ex, pc, 0, n - 1);
    return cnt >= phi && cnt - phi == 4;
}

static idx_t *A186780_terms = 0;
static size_t A186780_have = 0, A186780_cap = 0;
static idx_t A186780_next = 2;

seq_t a(idx_t n)
{
    while (A186780_have < (size_t)n) {
        while (!A186780_test(A186780_next)) A186780_next++;
        if (A186780_have == A186780_cap) {
            size_t nc = A186780_cap ? A186780_cap * 2 : 256;
            idx_t *np = (idx_t *)malloc(nc * sizeof(idx_t));
            for (size_t i = 0; i < A186780_have; i++) np[i] = A186780_terms[i];
            if (A186780_terms) free(A186780_terms);
            A186780_terms = np;
            A186780_cap = nc;
        }
        A186780_terms[A186780_have++] = A186780_next;
        A186780_next++;
    }
    return (seq_t)A186780_terms[n - 1];
}
