/*
 * A283978  a(2n) = 0, a(2n+1) = A002487(n) AND A002487(n+1), where AND is
 *          bitwise-and (A004198).
 * https://oeis.org/A283978
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(2n) = 0, a(2n+1) = A002487(n) & A002487(n+1); A002487(0)=0,
 *            A002487(1)=1, A002487(2k)=A002487(k),
 *            A002487(2k+1)=A002487(k)+A002487(k+1)
 * Range:     u8 n <= 8192, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8193 terms through n = 8192 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if ((n & 1) == 0) return 0;
    idx_t k = (n - 1) >> 1;
    idx_t pmax = k + 1;
    seq_t *p = mem_new(seq_t, (size_t)(pmax + 2));
    if (!p) return 0;
    p[0] = 0;
    p[1] = 1;
    for (idx_t i = 2; i <= pmax; ++i) {
        if ((i & 1) == 0) p[i] = p[i >> 1];
        else p[i] = p[(i - 1) >> 1] + p[(i + 1) >> 1];
    }
    seq_t result = p[k] & p[k + 1];
    mem_free(p);
    return result;
}
