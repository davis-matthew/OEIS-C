/*
 * A220663  Irregular table: row n (n>=1) consists of numbers 0..A084556(n)-1.
 * https://oeis.org/A220663
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = (n - 1 - sum_{i=1}^{m-1} i*i!) mod m, where m =
 *            A084556(n) is the block index with sum_{i<m} i*i! < n <=
 *            sum_{i<=m} i*i!
 * Range:     u8 n <= 5914, u16 n <= 5914, u32 n <= 5914, u64 n <= 5914,
 *            u128 n <= 5914, big any n
 * Validated: full, pass, 5914 terms through n = 5914 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    unsigned __int128 rem = (unsigned __int128)(n - 1);
    unsigned __int128 fact = 1;
    unsigned __int128 m = 1;
    for (;;) {
        fact *= m;
        unsigned __int128 block = fact * m;
        if (rem < block) break;
        rem -= block;
        ++m;
    }
    return (seq_t)(idx_t)(rem % m);
}
