/*
 * A141230  Odd numbers n for which A006694((n-1)/2)=4.
 * https://oeis.org/A141230
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th odd m with A006694((m-1)/2) = 4, i.e. the number of
 *            cyclotomic cosets of 2 mod m (excluding 0) is 4; found by search
 * Range:     u8 n <= 18, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

static bool a141230_has4(uint64_t m) {
    unsigned char *vis = (unsigned char *)calloc((size_t)m, 1);
    if (!vis) return false;
    int count = 0;
    for (uint64_t i = 1; i < m && count <= 4; i++) {
        if (!vis[i]) {
            count++;
            uint64_t c = i;
            do {
                vis[c] = 1;
                c = (c * 2) % m;
            } while (!vis[c]);
        }
    }
    free(vis);
    return count == 4;
}

seq_t a(idx_t n) {
    idx_t found = 0;
    uint64_t m = 1;
    while (found < n) {
        m += 2;
        if (a141230_has4(m)) found++;
    }
    return (seq_t)m;
}
