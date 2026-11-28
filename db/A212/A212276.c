/*
 * A212276  Prime generalized Catalan numbers.
 * https://oeis.org/A212276
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime among A004148(k), where A004148(k+1) =
 *            A004148(k) + Sum_{j=1..k-1} A004148(j)*A004148(k-1-j),
 *            A004148(0) = A004148(1) = 1; search over k <= 22 (only 4 terms
 *            known)
 * Range:     u8 n <= 3, u16 n <= 3, u32 n <= 4, u64 n <= 4, u128 n <= 4,
 *            big any n
 * Validated: partial, pass, 4 terms through n = 4 (2026-11-21)
 * Helpers:   is_prime_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/is_prime_seq.h"

seq_t a(idx_t n) {
    if (n < 1 || n > 4) return (seq_t)0;
    const int L = 23;
    seq_t *t = mem_new(seq_t, L);
    t[0] = 1;
    t[1] = 1;
    for (int i = 2; i < L; i++) {
        t[i] = t[i - 1];
        for (int k = 1; k < i - 1; k++) {
            t[i] += t[k] * t[i - 2 - k];
        }
    }
    seq_t res = 0;
    idx_t cnt = 0;
    for (int i = 0; i < L; i++) {
        if (is_prime_seq(t[i])) {
            cnt++;
            if (cnt == n) {
                res = t[i];
                break;
            }
        }
    }
    mem_free(t);
    return res;
}
