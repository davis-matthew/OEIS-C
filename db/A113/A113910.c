/*
 * A113910  Integers of the form (Lucas(i+1) - 2*A006206(i+2))/(A006206(i+2) -
 *          A006206(i)), i > 2; Lucas = A000204.
 * https://oeis.org/A113910
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1..4) = 3, 7, 5, 9; a(n) = A001359(n-2) for n >= 5 (lesser of
 *            twin primes, conjectured in OEIS)
 * Range:     u8 n <= 19, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *A113910_tw = NULL;
static size_t A113910_cnt = 0;
static uint64_t A113910_lim = 0;

static void A113910_extend(uint64_t newlim) {
    unsigned char *comp = (unsigned char *)malloc((size_t)(newlim + 3));
    uint64_t i, j, top = newlim + 2;
    size_t cap = 1024, c = 0;
    uint64_t *list;
    memset(comp, 0, (size_t)(newlim + 3));
    comp[0] = comp[1] = 1;
    for (i = 2; i <= top / i; i++)
        if (!comp[i])
            for (j = i * i; j <= top; j += i) comp[j] = 1;
    list = (uint64_t *)malloc(cap * sizeof(uint64_t));
    for (i = 2; i <= newlim; i++) {
        if (!comp[i] && !comp[i + 2]) {
            if (c == cap) {
                cap *= 2;
                list = (uint64_t *)realloc(list, cap * sizeof(uint64_t));
            }
            list[c++] = i;
        }
    }
    free(comp);
    free(A113910_tw);
    A113910_tw = list;
    A113910_cnt = c;
    A113910_lim = newlim;
}

static uint64_t A113910_twin(uint64_t n) {
    while ((uint64_t)A113910_cnt < n) {
        uint64_t nl = A113910_lim ? A113910_lim * 2 : 4096;
        A113910_extend(nl);
    }
    return A113910_tw[n - 1];
}

seq_t a(idx_t n) {
    if (n == 1) return (seq_t)3;
    if (n == 2) return (seq_t)7;
    if (n == 3) return (seq_t)5;
    if (n == 4) return (seq_t)9;
    return (seq_t)A113910_twin((uint64_t)n - 2);
}
