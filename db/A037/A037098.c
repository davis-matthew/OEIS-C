/*
 * A037098  Sequence A037093 shown in octal.
 * https://oeis.org/A037098
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A007094(A037093(n)), where A037093(n) = Sum_{i>=0} bit i
 *            of F(n+i) * 2^i (stopping when F(n+i) < 2^i) and A007094 writes
 *            its argument's octal digits as a decimal number
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 14, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A037093_fib_cache = NULL;
static idx_t A037093_fib_count = 0;

static void A037093_ensure_fib(idx_t idx)
{
    if (A037093_fib_cache == NULL) {
        A037093_fib_cache = mem_new(seq_t, 2);
        A037093_fib_cache[0] = (seq_t)0;
        A037093_fib_cache[1] = (seq_t)1;
        A037093_fib_count = 2;
    }
    while (A037093_fib_count <= idx) {
        seq_t next = A037093_fib_cache[A037093_fib_count - 1] + A037093_fib_cache[A037093_fib_count - 2];
        size_t new_cap = (size_t)A037093_fib_count * 2;
        if (new_cap <= (size_t)A037093_fib_count) {
            new_cap = (size_t)A037093_fib_count + 1;
        }
        seq_t *tmp = mem_resize(seq_t, A037093_fib_cache, new_cap);
        if (tmp == NULL) abort();
        A037093_fib_cache = tmp;
        A037093_fib_cache[A037093_fib_count++] = next;
    }
}

static seq_t A037093_a(idx_t n)
{
    seq_t result = (seq_t)0;
    idx_t i = (idx_t)0;
    seq_t mask = (seq_t)1;
    const idx_t maxbits = (idx_t)(sizeof(seq_t) * 8);

    while (i < maxbits) {
        idx_t idx = n + i;
        A037093_ensure_fib(idx);
        seq_t f = A037093_fib_cache[idx];

        if (f < mask) {
            break;
        }
        if ((f & mask) != 0) {
            result += mask;
        }
        if (i + 1 >= maxbits) {
            break;
        }
        mask <<= 1;
        i++;
    }
    return result;
}

static seq_t A007094_a(seq_t x)
{
    seq_t result = 0;
    seq_t p = 1;
    while (x > 0) {
        seq_t digit = x % 8;
        result += digit * p;
        p *= 10;
        x /= 8;
    }
    return result;
}

seq_t a(idx_t n)
{
    return A007094_a(A037093_a(n));
}
