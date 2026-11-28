/*
 * A152021  Numbers a(n) are obtained by the direct application of sieve of
 *          Eratosthenes for A000695: retaining A000695(2)=4, we delete all
 *          multiples of 4, which are more than 4; retaining A000695(3)=5, we
 *          delete all multiples of 5, which are more than 5, etc.
 * https://oeis.org/A152021
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th term of A000695(k), k>=2, not divisible by any
 *            earlier A000695(j), 2<=j<k (sieve with survivors)
 * Range:     u8 n <= 6, u16 n <= 46, u32 n <= 46, u64 n <= 46, u128 n <= 46,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 46 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A000695_a(idx_t n) {
    seq_t result = 0;
    seq_t power_of_4 = 1;
    while (n > 0) {
        if (n & 1) {
            result += power_of_4;
        }
        n >>= 1;
        power_of_4 *= 4;
    }
    return result;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    seq_t *surv = mem_new(seq_t, (size_t)n);
    idx_t cnt = 0;
    idx_t k = 2;
    seq_t out = 0;
    while (cnt < n) {
        seq_t b = A000695_a(k);
        bool ok = true;
        for (idx_t i = 0; i < cnt; i++) {
            if (b % surv[i] == 0) { ok = false; break; }
        }
        if (ok) {
            surv[cnt++] = b;
            out = b;
        }
        k++;
    }
    mem_free(surv);
    return out;
}
