/*
 * A160172  T-toothpick sequence (see Comments lines for definition).
 * https://oeis.org/A160172
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, nice
 * Formula:   a(n) = a(n-1) + A160173(n), a(0)=0, a(1)=1, a(2)=4
 *            (A160173(0)=0, A160173(1)=1, A160173(2)=3, A160173(n) =
 *            (2/3)*(3^wt(n-1)+3^wt(n-2)) + 1 for n>=3, wt = binary weight)
 * Range:     u8 n <= 15, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 50 (2026-11-21)
 * Helpers:   pow3
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/pow3.h"

static int A160172_pc(idx_t x) {
    return __builtin_popcountll((unsigned long long)x);
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    seq_t s = 1;
    if (n == 1) return s;
    s += 3;
    if (n == 2) return s;
    for (idx_t k = 3; k <= n; ++k) {
        seq_t sum = pow3((idx_t)A160172_pc(k - 1)) + pow3((idx_t)A160172_pc(k - 2));
        s += (sum / 3) * 2 + 1;
    }
    return s;
}
