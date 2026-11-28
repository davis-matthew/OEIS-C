/*
 * A045989  a(n) = A045954(n)/2.
 * https://oeis.org/A045989
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A045954(n)/2; computed by a lucky-number-style sieve on
 *            1,2,3,...: after the first term, repeatedly delete every
 *            (2*s)-th survivor, where s is the next surviving value
 * Range:     u8 n <= 91, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    static size_t *cache = NULL;
    static size_t cache_len = 0;

    if (n == 0) return 0;

    if ((size_t)n <= cache_len) {
        return (seq_t)cache[n - 1];
    }

    size_t need = (size_t)n;
    size_t m = need * 15;
    if (m < 64) m = 64;

    while (1) {
        size_t *list = (size_t *)malloc(m * sizeof(size_t));
        for (size_t i = 0; i < m; ++i) list[i] = i + 1;
        size_t len = m;

        size_t i = 1;
        while (i < len) {
            size_t step = list[i] * 2;
            if (step > len) break;
            size_t write = 0;
            /* elements before the first removal position stay in place */
            for (size_t read = 0; read < len; ++read) {
                if ((read + 1) % step != 0) {
                    list[write++] = list[read];
                }
            }
            len = write;
            ++i;
        }

        if (len >= need) {
            free(cache);
            cache = list;
            cache_len = len;
            break;
        } else {
            free(list);
            m <<= 1;
        }
    }

    return (seq_t)cache[n - 1];
}
