/*
 * A141275  Composite indices associated with A141274.
 * https://oeis.org/A141275
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = index (0-based, 4 -> 0) among composites of the n-th
 *            composite k with k+1 prime and that index prime; found by a
 *            search
 * Range:     u8 n <= 14, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime.h"

seq_t a(idx_t n)
{
    static idx_t *terms = NULL;
    static size_t len = 0, cap = 0;
    static idx_t next_num = 4;
    static idx_t comp_index = 0;

    if (n == 0)
        return (seq_t)0;

    while (len < (size_t)n) {
        idx_t curr = next_num;
        if (!is_prime(curr)) {
            if (is_prime(comp_index) && is_prime(curr + 1)) {
                if (len == cap) {
                    size_t nc = cap ? 2 * cap : 16;
                    idx_t *tmp = (idx_t *)realloc(terms, nc * sizeof(idx_t));
                    if (!tmp)
                        abort();
                    terms = tmp;
                    cap = nc;
                }
                terms[len++] = comp_index;
            }
            ++comp_index;
        }
        next_num = curr + 1;
    }
    return (seq_t)terms[(size_t)(n - 1)];
}
