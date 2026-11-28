/*
 * A165091  a(n) = A165090(n)/7.
 * https://oeis.org/A165091
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = A165090(n)/7, where A165090 is the base-8 Kaprekar map
 *            (digits sorted descending minus digits sorted ascending). Since
 *            8^k - 1 = 7*r_k with r_k = (8^k-1)/7, a(n) = Sum_k (desc_k -
 *            asc_k)*r_k, computed without overflowing intermediates
 * Range:     u8 n <= 515, u16 n <= 4096, u32 n <= 4096, u64 n <= 4096,
 *            u128 n <= 4096, big any n
 * Validated: full, pass, 4097 terms through n = 4096 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    uint8_t asc[24];
    size_t len = 0;
    idx_t tmp = n;

    if (tmp == 0) {
        asc[0] = 0;
        len = 1;
    } else {
        while (tmp > 0) {
            asc[len++] = (uint8_t)(tmp & 7);
            tmp >>= 3;
        }
    }

    for (size_t i = 1; i < len; ++i) {
        uint8_t key = asc[i];
        int j = (int)i - 1;
        while (j >= 0 && asc[j] > key) {
            asc[j + 1] = asc[j];
            --j;
        }
        asc[j + 1] = key;
    }

    /* position k (0 = least significant): desc digit = asc[k], asc digit = asc[len-1-k] */
    seq_t pos = 0, neg = 0;
    seq_t r = 0; /* (8^k - 1)/7 */
    for (size_t k = 0; k < len; ++k) {
        pos += (seq_t)asc[k] * r;
        neg += (seq_t)asc[len - 1 - k] * r;
        r = r * 8 + 1;
    }
    return pos - neg;
}
