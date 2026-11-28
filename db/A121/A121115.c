/*
 * A121115  Related to enumeration of rooted catapolyoctagons (see Cyvin
 *          reference for precise definition).
 * https://oeis.org/A121115
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..n-1} A036758(i)*A036758(n-i); A036758 via
 *            recurrence 4n(2n+1)b(n) = 2(38n^2-59n+24)b(n-1) +
 *            42(4n^2-4n-7)b(n-2) - 98(13n-31)(n-3)b(n-3) +
 *            343(n-3)(n-4)b(n-4), b(1)=1, b(2)=5, b(3)=31, b(4)=216
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 22, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"
#ifdef __cplusplus
#include <type_traits>
typedef std::conditional<std::is_class<seq_t>::value, seq_t, unsigned __int128>::type a121115_w;
#else
typedef unsigned __int128 a121115_w;
#endif

seq_t a(idx_t n)
{
    if (n < 2) return 0;
    a121115_w *b = mem_new(a121115_w, n + 1);
    b[1] = 1;
    if (n >= 2) b[2] = 5;
    if (n >= 3) b[3] = 31;
    if (n >= 4) b[4] = 216;
    for (idx_t k = 5; k < n; ++k) {
        a121115_w nk = (a121115_w)k;
        a121115_w c1 = 2 * (38 * nk * nk - 59 * nk + 24);
        a121115_w c2 = 42 * (4 * nk * nk - 4 * nk - 7);
        a121115_w c3 = 98 * (13 * nk - 31) * (nk - 3);
        a121115_w c4 = 343 * (nk - 3) * (nk - 4);
        a121115_w num = c1 * b[k - 1] + c2 * b[k - 2] + c4 * b[k - 4] - c3 * b[k - 3];
        b[k] = num / (4 * nk * (2 * nk + 1));
    }
    seq_t s = 0;
    for (idx_t i = 1; i < n; ++i) {
        s += (seq_t)b[i] * (seq_t)b[n - i];
    }
    mem_free(b);
    return s;
}
