/*
 * A130028  A129686 * A054523.
 * https://oeis.org/A130028
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = [k|n]*phi(n/k) + [n>=3]*[k|(n-2)]*phi((n-2)/k), read by
 *            rows (A129686 * A054523)
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   isqrt, totient
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/totient.h"
#include "../utils/isqrt.h"

seq_t a(idx_t n)
{
    idx_t r = (isqrt((idx_t)8 * n + 1) - 1) / 2;
    while (r * (r + 1) / 2 < n) ++r;
    while (r > 1 && (r - 1) * r / 2 >= n) --r;
    idx_t k = n - (r - 1) * r / 2;

    seq_t v = 0;
    if (r % k == 0)
        v += totient(r / k);
    if (r >= 3 && k <= r - 2 && (r - 2) % k == 0)
        v += totient((r - 2) / k);
    return v;
}
