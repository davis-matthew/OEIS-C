/*
 * A046526  Numbers common to A033950 and A035033.
 * https://oeis.org/A046526
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, fini, full
 * Formula:   a(n) = n-th k such that d(k) divides k and k <= d(k)^2, where d
 *            = A000005 (sieve search; finite sequence)
 * Range:     u8 n <= 20, u16 n <= 26, u32 n <= 26, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 26 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    const uint32_t LIMIT = 200000;
    static uint32_t terms[1024];
    static uint32_t cnt = 0;
    static int done = 0;

    if (!done) {
        uint32_t *d = (uint32_t *)calloc(LIMIT + 1, sizeof(uint32_t));
        if (!d) return (seq_t)0;
        for (uint32_t i = 1; i <= LIMIT; ++i)
            for (uint32_t j = i; j <= LIMIT; j += i)
                ++d[j];
        for (uint32_t k = 1; k <= LIMIT; ++k) {
            uint64_t dk = d[k];
            if ((uint64_t)k % dk == 0 && (uint64_t)k <= dk * dk) {
                if (cnt < 1024) terms[cnt++] = k;
            }
        }
        free(d);
        done = 1;
    }

    if (n >= 1 && n <= (idx_t)cnt)
        return (seq_t)terms[(size_t)(n - 1)];
    return (seq_t)0;
}
