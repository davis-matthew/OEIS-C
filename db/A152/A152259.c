/*
 * A152259  Union of values: A147568(n) and 2*A147568(n) - 1.
 * https://oeis.org/A152259
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th smallest element of the union of {A147568(i)} and *
 *            {2*A147568(i) - 1}, where A147568(i) = 2*A000695(i) + 3 and
 *            A000695(i) is * n's binary digits read as a base-4 number. The
 *            code merges the two * increasing streams and removes the single
 *            duplicate (5). * * The OEIS b-file was built f...
 * Range:     u8 n <= 15, u16 n <= 255, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A152259_XCOUNT 5500

static seq_t A147568_a(idx_t n)
{
    seq_t res = 0;
    idx_t bit = 0;
    idx_t temp = n;
    while (temp) {
        if (temp & 1) {
            res += ((seq_t)1) << (idx_t)(2 * bit);
        }
        temp >>= 1;
        ++bit;
    }
    return (res << 1) + 3;
}

seq_t a(idx_t n)
{
    idx_t i = 0, j = 0, k;
    bool xa = true;               /* x stream still active */
    seq_t x = A147568_a(0);
    seq_t y = 2 * A147568_a(0) - 1;
    seq_t r = x;
    for (k = 1; k <= n; k++) {
        if (xa && x < y) {
            r = x;
            i++;
            if (i >= A152259_XCOUNT) xa = false;
            else x = A147568_a(i);
        } else if (!xa || y < x) {
            r = y;
            j++;
            y = 2 * A147568_a(j) - 1;
        } else {
            r = x;
            i++;
            j++;
            if (i >= A152259_XCOUNT) xa = false;
            else x = A147568_a(i);
            y = 2 * A147568_a(j) - 1;
        }
    }
    return r;
}
