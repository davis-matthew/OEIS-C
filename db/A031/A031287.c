/*
 * A031287  Position of n-th 0 in A007376.
 * https://oeis.org/A031287
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less, base, look
 * Formula:   a(n) = index (0-based) of the n-th digit 0 in the concatenation
 *            0,1,2,3,... (A007376); computed by an incremental scan with
 *            memoization
 * Range:     u8 n <= 23, u16 n <= 5563, u32 n <= 10001, u64 n <= 10001,
 *            u128 n <= 10001, big any n
 * Validated: full, pass, 10001 terms through n = 10001 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static seq_t *cache = NULL;
    static size_t cap = 0;
    static size_t len = 0;
    static seq_t pos = 1;      /* stream index of next number's first digit */
    static idx_t num = 1;      /* next number to process */

    if (cache == NULL) {
        cap = 1024;
        cache = mem_new(seq_t, cap);
        cache[0] = 0;          /* the leading digit 0 at index 0 */
        len = 1;
    }

    while ((idx_t)len < n) {
        unsigned char buf[24];
        int dl = 0;
        idx_t t = num;
        while (t > 0) {
            buf[dl++] = (unsigned char)(t % 10);
            t /= 10;
        }
        for (int i = dl - 1; i >= 0; --i) {
            if (buf[i] == 0) {
                if (len >= cap) {
                    cap *= 2;
                    cache = mem_resize(seq_t, cache, cap);
                }
                cache[len++] = pos;
            }
            ++pos;
        }
        ++num;
    }
    return cache[(size_t)(n - 1)];
}
