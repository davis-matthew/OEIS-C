/*
 * A174042  Places n for which A046132(n) and A006512(n) is a twin prime pair.
 * https://oeis.org/A174042
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th index k such that |A046132(k) - A006512(k)| = 2
 *            (both are always prime); computed by a incremental search over
 *            both prime lists
 * Range:     u8 n <= 7, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

seq_t a(idx_t n)
{
    static uint64_t *found = NULL;
    static uint64_t found_len = 0, found_cap = 0;
    static uint64_t k = 0;           /* pairs consumed so far */
    static uint64_t cp = 3;          /* next cousin candidate (smaller member) */
    static uint64_t tp = 5;          /* next twin candidate (larger member) */

    while (found_len < (uint64_t)n) {
        uint64_t x, y;
        while (!(is_prime_u64(cp) && is_prime_u64(cp + 4))) cp += 2;
        x = cp + 4;
        cp += 2;
        while (!(is_prime_u64(tp) && is_prime_u64(tp - 2))) tp += 2;
        y = tp;
        tp += 2;
        k++;
        if (x + 2 == y || y + 2 == x) {
            if (found_len == found_cap) {
                uint64_t nc = found_cap ? found_cap * 2 : 64;
                uint64_t *t = (uint64_t *)realloc(found, nc * sizeof(uint64_t));
                if (!t) abort();
                found = t;
                found_cap = nc;
            }
            found[found_len++] = k;
        }
    }
    return (seq_t)found[(uint64_t)n - 1];
}
