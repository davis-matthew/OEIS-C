/*
 * A032112  "BIJ" (reversible, indistinct, labeled) transform of 2,1,1,1...
 * https://oeis.org/A032112
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A006155(n)+1)/2 for n >= 2, with a(1) = 2; A006155(n) =
 *            n*A006155(n-1) + Sum_{k=0..n-1} binomial(n,k)*A006155(k),
 *            A006155(0) = 1
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 9, u64 n <= 16, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 17 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/binomial.h"
#include "../utils/mem.h"

static seq_t *A006155_cache = NULL;
static idx_t A006155_cache_size = 0;

static seq_t A006155_a(idx_t n) {
    if (A006155_cache_size == 0) {
        A006155_cache = mem_new(seq_t, (n + 1));
        A006155_cache[0] = 1;
        for (idx_t i = 1; i <= n; i++) {
            seq_t term1 = (seq_t)i * A006155_cache[i - 1];
            seq_t sum = 0;
            for (idx_t k = 0; k < i; k++) {
                sum = sum + binomial(i, k) * A006155_cache[k];
            }
            A006155_cache[i] = term1 + sum;
        }
        A006155_cache_size = n + 1;
        return A006155_cache[n];
    }

    if (n < A006155_cache_size) {
        return A006155_cache[n];
    }

    A006155_cache = mem_resize(seq_t, A006155_cache, (n + 1));

    for (idx_t i = A006155_cache_size; i <= n; i++) {
        seq_t term1 = (seq_t)i * A006155_cache[i - 1];
        seq_t sum = 0;
        for (idx_t k = 0; k < i; k++) {
            sum = sum + binomial(i, k) * A006155_cache[k];
        }
        A006155_cache[i] = term1 + sum;
    }

    A006155_cache_size = n + 1;
    return A006155_cache[n];
}

seq_t a(idx_t n) {
    if (n <= 1) {
        return 2;
    }
    seq_t v = A006155_a(n);
    return (v + 1) / 2;
}
