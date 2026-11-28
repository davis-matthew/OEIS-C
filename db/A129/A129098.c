/*
 * A129098  a(n) = A129095(2^n + 2^(n-1) - 1) for n>=1.
 * https://oeis.org/A129098
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A129095(2^n + 2^(n-1) - 1), where A129095(1) = 1,
 *            A129095(m) = A129095(m/2) for even m, A129095(m) =
 *            2*A129095(m-1) + A129095(m-2) for odd m > 1
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 9, u64 n <= 13, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t N = ((idx_t)3 << (n - 1)) - 1;
    seq_t *b = mem_new(seq_t, N + 2);
    b[1] = 1;
    for (idx_t i = 2; i <= N; i++) {
        if ((i & 1) == 0)
            b[i] = b[i / 2];
        else
            b[i] = b[i - 1] * 2 + b[i - 2];
    }
    seq_t r = b[N];
    mem_free(b);
    return r;
}
