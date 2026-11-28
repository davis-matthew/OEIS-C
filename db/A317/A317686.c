/*
 * A317686  a(1) = a(2) = 1; for n >= 3, a(n) = a(t(n)) + a(n-t(n)) where t =
 *          A063882.
 * https://oeis.org/A317686
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = a(t(n)) + a(n-t(n)) for n >= 3, a(1) = a(2) = 1, where t
 *            = A063882: t(n) = t(n-t(n-1)) + t(n-t(n-4)), t(1..4) = 1
 * Range:     u8 n <= 77, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 77 terms through n = 77 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A317686_av = NULL;
static idx_t *A317686_tv = NULL;
static size_t A317686_cap = 0;
static idx_t A317686_max = 0;

seq_t a(idx_t n)
{
    if (n < 1) n = 1;
    if (n > A317686_max) {
        size_t need = (size_t)n + 1;
        if (A317686_cap < need) {
            size_t nc = A317686_cap ? A317686_cap : 16;
            while (nc < need) nc <<= 1;
            seq_t *na = mem_resize(seq_t, A317686_av, nc);
            if (na == NULL) abort();
            A317686_av = na;
            idx_t *nt = mem_resize(idx_t, A317686_tv, nc);
            if (nt == NULL) abort();
            A317686_tv = nt;
            A317686_cap = nc;
        }
        for (idx_t i = A317686_max + 1; i <= n; ++i) {
            idx_t t;
            if (i <= 4) {
                t = 1;
            } else {
                t = A317686_tv[(size_t)(i - A317686_tv[(size_t)(i - 1)])]
                  + A317686_tv[(size_t)(i - A317686_tv[(size_t)(i - 4)])];
            }
            A317686_tv[(size_t)i] = t;
            if (i <= 2) {
                A317686_av[(size_t)i] = (seq_t)1;
            } else {
                A317686_av[(size_t)i] = A317686_av[(size_t)t] + A317686_av[(size_t)(i - t)];
            }
        }
        A317686_max = n;
    }
    return A317686_av[(size_t)n];
}
