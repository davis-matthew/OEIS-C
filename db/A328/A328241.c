/*
 * A328241  Numbers n for which A327860(n) = A003415(A276086(n)) is not a
 *          squarefree number.
 * https://oeis.org/A328241
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: n is a term iff A003415(A276086(n)) is not squarefree.
 *            Write N = A276086(n) = Prod p_k^d_k, where d_k are the
 *            primorial-base digits of n. Then N' = G*T with G = Prod
 *            p_k^(d_k-1) over d_k>0, and T = Sum_k d_k * Prod_{j!=k, d_j>0}
 *            p_j. N' is squarefree iff every d_k <= 2, T is squarefree an...
 * Range:     u8 n <= 187, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

static bool A328241_sqfree_u64(uint64_t x) {
    if (x == 0) return false;
    for (uint64_t p = 2; p * p <= x; p++) {
        if (x % p == 0) {
            x /= p;
            if (x % p == 0) return false;
        }
    }
    return true;
}

static bool A328241_test(uint64_t m) {
    static const uint64_t pr[] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    if (m == 0) return true; /* A003415(1) = 0 is not squarefree */
    unsigned d[16];
    int len = 0;
    uint64_t r = m;
    while (r > 0 && len < 16) {
        d[len] = (unsigned)(r % pr[len]);
        r /= pr[len];
        len++;
    }
    for (int k = 0; k < len; k++)
        if (d[k] > 2) return true; /* p^2 divides N' */
    unsigned __int128 T = 0;
    for (int k = 0; k < len; k++) {
        if (d[k] == 0) continue;
        unsigned __int128 q = d[k];
        for (int j = 0; j < len; j++)
            if (j != k && d[j] > 0) q *= pr[j];
        T += q;
    }
    if (T == 0) return true;
    /* primes with digit 2 divide G; if they also divide T, p^2 | N' */
    for (int k = 0; k < len; k++)
        if (d[k] == 2 && T % pr[k] == 0) return true;
    if (T >> 64) return false; /* not reached for practical m */
    return !A328241_sqfree_u64((uint64_t)T);
}

seq_t a(idx_t n) {
    static uint64_t *terms = NULL;
    static size_t cnt = 0, cap = 0;
    static uint64_t next_m = 0;
    while (cnt < (size_t)n) {
        if (A328241_test(next_m)) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 1024;
                terms = (uint64_t *)realloc(terms, cap * sizeof(uint64_t));
                if (!terms) abort();
            }
            terms[cnt++] = next_m;
        }
        next_m++;
    }
    return (seq_t)terms[(size_t)n - 1];
}
