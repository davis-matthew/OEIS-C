/*
 * A386687  Partial sums of A386369.
 * https://oeis.org/A386687
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{k=1..n} A386369(k), where A386369(1)=0 and, for k>1,
 *            A386369(k) = k-1 if the sum of the first k-1 terms is a square,
 *            else A386369(k-1). Computed iteratively
 * Range:     u8 n <= 26, u16 n <= 222, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_square, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/is_square.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static seq_t *S = NULL;
    static size_t len = 0, cap = 0;
    static seq_t last = 0;

    if (n < 1) return 0;

    if (len == 0) {
        cap = 16;
        S = mem_new(seq_t, cap);
        S[0] = 0;
        last = 0;
        len = 1;
    }

    while (len < (size_t)n) {
        seq_t sum = S[len - 1];
        seq_t next = is_square(sum) ? (seq_t)len : last;
        if (len == cap) {
            cap <<= 1;
            S = mem_resize(seq_t, S, cap);
        }
        S[len] = sum + next;
        last = next;
        len++;
    }

    return S[(size_t)n - 1];
}
