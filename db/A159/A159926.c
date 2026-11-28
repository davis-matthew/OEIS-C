/*
 * A159926  The sum of all terms in row 1 through m of triangle A159924.
 * https://oeis.org/A159926
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(m) = a(m-1) + R(m), a(1) = 1, where R(1) = 1 and R(m) = R(m-1)
 *            + (m-1)*a(m-1) + 1 (R = A159925, row sums of A159924)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 19, u128 n <= 33,
 *            big any n
 * Validated: full, pass, 449 terms through n = 449 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A159926_S = NULL;
static size_t A159926_cap = 0;
static size_t A159926_max = 0;
static seq_t A159926_R = 0;

seq_t a(idx_t n)
{
    if (n < 1)
        return (seq_t)0;
    size_t need = (size_t)n;
    if (A159926_cap < need + 1) {
        size_t nc = A159926_cap ? A159926_cap : 16;
        while (nc < need + 1)
            nc <<= 1;
        if (A159926_S == NULL)
            A159926_S = mem_new(seq_t, nc);
        else
            A159926_S = mem_resize(seq_t, A159926_S, nc);
        A159926_cap = nc;
    }
    while (A159926_max < need) {
        size_t i = A159926_max + 1;
        if (i == 1) {
            A159926_R = (seq_t)1;
            A159926_S[1] = (seq_t)1;
        } else {
            A159926_R = A159926_R + (seq_t)(i - 1) * A159926_S[i - 1] + (seq_t)1;
            A159926_S[i] = A159926_S[i - 1] + A159926_R;
        }
        A159926_max = i;
    }
    return A159926_S[need];
}
