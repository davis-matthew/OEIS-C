/*
 * A024946  s(n+3)/2, where s is A024945.
 * https://oeis.org/A024946
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = s(n+3)/2, where s = A024945: s(m) =
 *            Sum_{i=1..floor((m+2)/4)} s(2i-1)*s(m-2i+1), s(1)=s(2)=1, s(3)=2
 * Range:     u8 n <= 9, u16 n <= 17, u32 n <= 33, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A024946_cache = NULL;
static idx_t  A024946_max = 0;
static size_t A024946_cap = 0;

static void A024946_grow(idx_t n)
{
    if ((size_t)n + 1 <= A024946_cap)
        return;
    size_t new_cap = ((size_t)n + 1) * 2;
    seq_t *p = mem_resize(seq_t, A024946_cache, new_cap);
    if (!p)
        exit(1);
    A024946_cache = p;
    A024946_cap = new_cap;
}

static seq_t A024945_s(idx_t n)
{
    if (n < 1)
        return 0;
    if (n <= A024946_max)
        return A024946_cache[n];
    A024946_grow(n);
    for (idx_t m = A024946_max + 1; m <= n; ++m) {
        seq_t val;
        if (m == 1 || m == 2)
            val = 1;
        else if (m == 3)
            val = 2;
        else {
            seq_t sum = 0;
            idx_t limit = (m + 2) / 4;
            for (idx_t i = 1; i <= limit; ++i) {
                idx_t k = 2 * i - 1;
                idx_t j = m - 2 * i + 1;
                sum += A024946_cache[k] * A024946_cache[j];
            }
            val = sum;
        }
        A024946_cache[m] = val;
    }
    A024946_max = n;
    return A024946_cache[n];
}

seq_t a(idx_t n)
{
    if (n < 1)
        return 0;
    return A024945_s(n + 3) / 2;
}
