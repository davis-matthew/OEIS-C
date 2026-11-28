/*
 * A140364  Values of e such that A139767 is 2.
 * https://oeis.org/A140364
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = the n-th odd e >= 3 such that A139767((e-1)/2) = 2; found
 *            by search, testing whether C_1 (powers of 2 mod e) plus pair
 *            sums cover all nonzero residues but C_1 alone does not
 * Range:     u8 n <= 40, u16 n <= 292, u32 n <= 292, u64 n <= 292,
 *            u128 n <= 292, big any n
 * Validated: full, pass, 292 terms through n = 292 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static int A140364_check(uint64_t e)
{
    uint32_t *S = (uint32_t *)malloc(e * sizeof(uint32_t));
    unsigned char *mark = (unsigned char *)calloc(e, 1);
    if (!S || !mark) { free(S); free(mark); return 0; }
    size_t ssz = 0;
    uint64_t v = 1;
    do {
        S[ssz++] = (uint32_t)v;
        mark[v] = 1;
        v = (v * 2) % e;
    } while (v != 1);
    uint64_t c = ssz;
    int res = 0;
    if (c == e - 1) { res = 0; goto done; }
    if ((uint64_t)ssz * (ssz + 1) / 2 + c < e - 1) { res = 0; goto done; }
    for (size_t i = 0; i < ssz && !res; i++) {
        for (size_t j = i; j < ssz; j++) {
            uint64_t y = (uint64_t)S[i] + S[j];
            if (y >= e) y -= e;
            if (y != 0 && !mark[y]) {
                mark[y] = 1;
                c++;
                if (c == e - 1) { res = 1; break; }
            }
        }
    }
done:
    free(S);
    free(mark);
    return res;
}

seq_t a(idx_t n)
{
    static uint64_t *found = NULL;
    static size_t cnt = 0, cap = 0;
    static uint64_t nexte = 3;
    while (cnt < (size_t)n) {
        if (A140364_check(nexte)) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 64;
                found = (uint64_t *)realloc(found, cap * sizeof(uint64_t));
            }
            found[cnt++] = nexte;
        }
        nexte += 2;
    }
    return (seq_t)found[n - 1];
}
