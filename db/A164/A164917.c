/*
 * A164917  Smallest number of steps to reach prime(n) by applying the map
 *          x->A060308(x) starting from any member of A164368.
 * https://oeis.org/A164917
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = steps from the start of its chain to prime(n), where
 *            chains follow x -> A060308(x) = largest prime <= 2x and start at
 *            A164368 (smallest primes not yet reached); computed by sieve +
 *            forward propagation
 * Range:     u8 n <= 106, u16 n <= 106, u32 n <= 106, u64 n <= 106,
 *            u128 n <= 106, big any n
 * Validated: partial, pass, 106 terms through n = 106 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static unsigned char *A164917_res = NULL;
static uint64_t A164917_cnt = 0;
static uint64_t A164917_lim = 0;

static void A164917_build(uint64_t L)
{
    unsigned char *comp = (unsigned char *)calloc((size_t)(2 * L + 2), 1);
    unsigned char *dep = (unsigned char *)malloc((size_t)(L + 1));
    uint64_t i, j, cnt = 0;
    unsigned char *res;
    if (!comp || !dep) exit(EXIT_FAILURE);
    memset(dep, 255, (size_t)(L + 1));
    comp[0] = comp[1] = 1;
    for (i = 2; i * i <= 2 * L; i++)
        if (!comp[i])
            for (j = i * i; j <= 2 * L; j += i)
                comp[j] = 1;
    for (i = 2; i <= L; i++) {
        uint64_t q;
        if (comp[i]) continue;
        cnt++;
        if (dep[i] == 255) dep[i] = 0;
        q = 2 * i;
        while (comp[q]) q--;
        if (q <= L && dep[q] == 255) dep[q] = (unsigned char)(dep[i] + 1);
    }
    res = (unsigned char *)malloc((size_t)cnt + 1);
    if (!res) exit(EXIT_FAILURE);
    cnt = 0;
    for (i = 2; i <= L; i++)
        if (!comp[i]) res[cnt++] = dep[i];
    free(comp);
    free(dep);
    free(A164917_res);
    A164917_res = res;
    A164917_cnt = cnt;
    A164917_lim = L;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (A164917_cnt < (uint64_t)n) {
        uint64_t L = A164917_lim ? A164917_lim : 1024;
        for (;;) {
            A164917_build(L);
            if (A164917_cnt >= (uint64_t)n) break;
            L *= 2;
        }
    }
    return (seq_t)A164917_res[n - 1];
}
