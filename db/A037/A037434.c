/*
 * A037434  Duplicate of A033170.
 * https://oeis.org/A037434
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th positive integer whose base-6 and base-7 digit sets
 *            are equal (search)
 * Range:     i8 n <= 7, i16 n <= 19, i32 n <= 19, i64 n <= 19, i128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A037434_cache = NULL;
static size_t A037434_sz = 0;
static size_t A037434_cap = 0;
static uint64_t A037434_last = 0;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A037434_sz < (size_t)n) {
        A037434_last++;
        uint64_t t = A037434_last;
        unsigned m6 = 0, m7 = 0;
        while (t > 0) {
            m6 |= 1u << (unsigned)(t % 6);
            t /= 6;
        }
        t = A037434_last;
        bool bad = false;
        while (t > 0) {
            unsigned d = (unsigned)(t % 7);
            if (d == 6) { bad = true; break; }
            m7 |= 1u << d;
            t /= 7;
        }
        if (!bad && m6 == m7) {
            if (A037434_sz == A037434_cap) {
                size_t nc = A037434_cap ? A037434_cap * 2 : 64;
                uint64_t *p = (uint64_t *)realloc(A037434_cache, nc * sizeof(uint64_t));
                if (!p) abort();
                A037434_cache = p;
                A037434_cap = nc;
            }
            A037434_cache[A037434_sz++] = A037434_last;
        }
    }
    return (seq_t)A037434_cache[n - 1];
}
