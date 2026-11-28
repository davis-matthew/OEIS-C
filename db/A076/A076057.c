/*
 * A076057  Numbers k such that Sum_{j=1..k} A006513(j) = 3*k/2.
 * https://oeis.org/A076057
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with Sum_{j=1..k} A006513(j) = 3*k/2, i.e.
 *            #{j<=k: A006513(j)=2} = #{j<=k: A006513(j)=1}; found by an
 *            incremental scan
 * Range:     u8 n <= 21, u16 n <= 182, u32 n <= 858, u64 n <= 858,
 *            u128 n <= 858, big any n
 * Validated: full, pass, 858 terms through n = 858 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static int A006513_par(uint64_t x) {
    unsigned c = 0;
    while (x != 1) {
        if (x & 1) x = (3 * x + 1) >> 1;
        else x >>= 1;
        c++;
    }
    return (int)(c & 1);
}

seq_t a(idx_t n) {
    static uint64_t *found = 0;
    static size_t cnt = 0, cap = 0;
    static uint64_t j = 0;
    static long long bal = 0;
    while (cnt < (size_t)n) {
        j++;
        bal += A006513_par(j) ? 1 : -1;
        if (bal == 0) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 1024;
                found = (uint64_t *)realloc(found, cap * sizeof(uint64_t));
            }
            found[cnt++] = j;
        }
    }
    return (seq_t)found[n - 1];
}
