/*
 * A354819  a(n) = 1 if n is a nonprime squarefree number, otherwise 0.
 * https://oeis.org/A354819
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 if n is a nonprime squarefree number; otherwise 0
 * Range:     u8 n <= 255, u16 n <= 65535, u32 n <= 100000, u64 n <= 100000,
 *            u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-20)
 * Helpers:   is_prime, is_squarefree
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime.h"
#include "../utils/is_squarefree.h"

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    return (is_squarefree((seq_t)n) && !is_prime((idx_t)n)) ? (seq_t)1 : (seq_t)0;
}
