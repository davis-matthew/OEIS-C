/*
 * A001838  Numbers k such that phi(k+2) = phi(k) + 2.
 * https://oeis.org/A001838
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, nice
 * Formula:   search for numbers k where phi(k+2) = phi(k) + 2
 * Range:     u8 n <= 29, u16 n <= 1146, u32 n <= 4327, u64 n <= 4224,
 *            u128 n <= 4261, big n <= 4277
 * Validated: full, timeout, 4277 terms through n = 4277 (2026-11-20)
 * Helpers:   totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/totient_u64.h"

seq_t a(idx_t n) {
    idx_t count = 0;
    idx_t k = 1;
    
    while (1) {
        if (totient_u64(k + 2) == totient_u64(k) + 2) {
            count++;
            if (count == n) {
                return (seq_t)k;
            }
        }
        k++;
    }
}
