/*
 * A121655  A trisection of A121653; a(n) = A121653(3*n+1) =
 *          A121652(3*n+1)^(1/3).
 * https://oeis.org/A121655
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = b(3n+1), where b(0)=1, b(m) = Sum_{k=0..floor((m-1)/3)}
 *            b(m-1-3k)*b(k)^3 for m>=1 (b = A121653, a(n) = A121653(3n+1))
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 17, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t N = 3 * n + 1;
    size_t len = (size_t)N + 1;
    seq_t *b = mem_new(seq_t, len);
    seq_t *cube = mem_new(seq_t, (size_t)n + 1);
    b[0] = (seq_t)1;
    cube[0] = (seq_t)1;
    for (idx_t i = 1; i <= N; ++i) {
        seq_t sum = 0;
        idx_t maxk = (i - 1) / 3;
        for (idx_t k = 0; k <= maxk; ++k) {
            sum += b[(size_t)(i - 1 - 3 * k)] * cube[(size_t)k];
        }
        b[(size_t)i] = sum;
        if (i <= n) cube[(size_t)i] = sum * sum * sum;
    }
    seq_t result = b[(size_t)N];
    mem_free(b);
    mem_free(cube);
    return result;
}
