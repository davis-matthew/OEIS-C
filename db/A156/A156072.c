/*
 * A156072  T(n,k) = 1 + a(n) - a(k) - a(n - k), where a(n) = A078012(n+2),
 *          triangle read by rows (n >= 0, 0 <= k <= n).
 * https://oeis.org/A156072
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(n,k) = 1 + b(n) - b(k) - b(n-k), b(n) = A078012(n+2), b(n) =
 *            b(n-1) + b(n-3) with A078012(0)=1, A078012(1)=A078012(2)=0;
 *            triangle read by rows
 * Range:     u8 n <= 160, u16 n <= 531, u32 n <= 1274, u64 n <= 1274,
 *            u128 n <= 1274, big any n
 * Validated: full, pass, 1275 terms through n = 1274 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t m)
{
    idx_t n = 0, rem = m;
    while (rem > n) { rem -= n + 1; n++; }
    idx_t k = rem;

    size_t len = (size_t)n + 3;
    seq_t *c = mem_new(seq_t, len);
    for (size_t i = 0; i < len; i++) {
        if (i == 0) c[i] = (seq_t)1;
        else if (i < 3) c[i] = (seq_t)0;
        else c[i] = c[i - 1] + c[i - 3];
    }
    seq_t r = (seq_t)1 + c[(size_t)n + 2];
    r = r - c[(size_t)k + 2];
    r = r - c[(size_t)(n - k) + 2];
    mem_free(c);
    return r;
}
