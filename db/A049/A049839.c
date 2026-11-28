/*
 * A049839  a(n) = Max_{k=1..n} T(n,k), array T as in A049837.
 * https://oeis.org/A049839
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Max_{k=1..n} T(n,k), T(n,k) = number of distinct values
 *            among n, k and all quotients and remainders (including the final
 *            0) in the Euclidean algorithm on (n,k); computed by direct
 *            simulation
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static int A049839_add(uint64_t *set, int cnt, uint64_t v)
{
    for (int i = 0; i < cnt; i++)
        if (set[i] == v) return cnt;
    set[cnt] = v;
    return cnt + 1;
}

seq_t a(idx_t n)
{
    int best = 0;
    for (uint64_t k = 1; k <= (uint64_t)n; k++) {
        uint64_t set[400];
        int cnt = 0;
        uint64_t x = (uint64_t)n, y = k;
        cnt = A049839_add(set, cnt, x);
        cnt = A049839_add(set, cnt, y);
        while (y != 0) {
            uint64_t q = x / y, r = x % y;
            cnt = A049839_add(set, cnt, q);
            cnt = A049839_add(set, cnt, r);
            x = y;
            y = r;
        }
        if (cnt > best) best = cnt;
    }
    return (seq_t)best;
}
