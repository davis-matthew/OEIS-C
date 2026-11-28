/*
 * A131786  Repeated terms in A131771; a(n) = A131770( (n+1)*(n+2)/2 - 1 ) for
 *          n>=0.
 * https://oeis.org/A131786
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A131770((n+1)*(n+2)/2 - 1), where A131770(0)=1,
 *            A131770(i) = A131770(i-1) + A131770(i - t(i)), t(i) =
 *            floor((sqrt(8*i+17)-3)/2)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 11, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A131786_c = NULL;
static size_t A131786_size = 0;
static size_t A131786_cap = 0;
static uint64_t A131786_t = 0; /* t for index A131786_size-1 */

seq_t a(idx_t n)
{
    uint64_t N = ((uint64_t)n + 1) * ((uint64_t)n + 2) / 2 - 1;
    if (A131786_c == NULL) {
        A131786_cap = 64;
        A131786_c = mem_new(seq_t, A131786_cap);
        if (!A131786_c) abort();
        A131786_c[0] = (seq_t)1;
        A131786_size = 1;
        A131786_t = 0;
    }
    if (N < A131786_size) return A131786_c[N];
    if (N + 1 > A131786_cap) {
        size_t nc = A131786_cap;
        while (nc < (size_t)(N + 1)) nc <<= 1;
        seq_t *tmp = mem_resize(seq_t, A131786_c, nc);
        if (!tmp) abort();
        A131786_c = tmp;
        A131786_cap = nc;
    }
    for (uint64_t i = A131786_size; i <= N; ++i) {
        /* t = largest k with (2k+3)^2 <= 8i+17 */
        uint64_t r = 8 * i + 17;
        while ((2 * (A131786_t + 1) + 3) * (2 * (A131786_t + 1) + 3) <= r)
            ++A131786_t;
        A131786_c[i] = A131786_c[i - 1] + A131786_c[i - A131786_t];
    }
    A131786_size = (size_t)N + 1;
    return A131786_c[N];
}
