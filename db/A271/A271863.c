/*
 * A271863  Recursive sequence based on the central polygonal numbers
 *          (A000124) and A004736.
 * https://oeis.org/A271863
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   Start with L = natural numbers 1,2,3,...; for step s =
 *            1,2,3,...: let k = A004736(s), v = L[k] (current value), reverse
 *            L[s+1..s+v]; a(n) = L[n] after steps 1..n-1
 * Range:     u8 n <= 233, u16 n <= 1082, u32 n <= 1082, u64 n <= 1082,
 *            u128 n <= 1082, big any n
 * Validated: full, pass, 1082 terms through n = 1082 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t cap = N + 64;
    size_t i;
    seq_t *L = mem_new(seq_t, cap + 1);
    for (i = 1; i <= cap; i++) L[i] = (seq_t)i;

    size_t r = 1, j = 1;
    for (size_t s = 1; s < N; s++) {
        size_t k = r - j + 1;
        size_t v = (size_t)(long long)L[k];
        size_t need = s + v;
        if (need > cap) {
            size_t newcap = need * 2;
            L = mem_resize(seq_t, L, newcap + 1);
            for (i = cap + 1; i <= newcap; i++) L[i] = (seq_t)i;
            cap = newcap;
        }
        size_t lo = s + 1, hi = s + v;
        while (lo < hi) {
            seq_t t = L[lo];
            L[lo] = L[hi];
            L[hi] = t;
            lo++;
            hi--;
        }
        j++;
        if (j > r) { r++; j = 1; }
    }
    seq_t res = L[N];
    mem_free(L);
    return res;
}
