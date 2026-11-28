/*
 * A283479  First differences of A283474.
 * https://oeis.org/A283479
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A283474(n) - A283474(n-1) = A283474(n - A002487(n)) for n
 *            > 1, a(1) = 1; A283474(0) = 0, A283474(1) = 1, A283474(n) =
 *            A283474(n-1) + A283474(n - A002487(n))
 * Range:     u8 n <= 15, u16 n <= 35, u32 n <= 91, u64 n <= 231,
 *            u128 n <= 623, big any n
 * Validated: full, pass, 1025 terms through n = 1025 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static uint64_t A283479_stern(idx_t n) {
    uint64_t x = 1, y = 0;
    while (n > 0) {
        if (n & 1) y += x; else x += y;
        n >>= 1;
    }
    return y;
}

static seq_t *A283479_tab = NULL;
static idx_t A283479_cnt = 0;

static seq_t A283474_a(idx_t n) {
    if (n >= A283479_cnt) {
        idx_t newcnt = n + 1;
        if (newcnt < 2 * A283479_cnt) newcnt = 2 * A283479_cnt;
        if (newcnt < 16) newcnt = 16;
        A283479_tab = mem_resize(seq_t, A283479_tab, (size_t)newcnt);
        idx_t i = A283479_cnt;
        if (i == 0) {
            A283479_tab[0] = 0;
            A283479_tab[1] = 1;
            i = 2;
        }
        for (; i < newcnt; i++) {
            idx_t j = i - (idx_t)A283479_stern(i);
            A283479_tab[i] = A283479_tab[i - 1] + A283479_tab[j];
        }
        A283479_cnt = newcnt;
    }
    return A283479_tab[n];
}

seq_t a(idx_t n) {
    if (n <= 1) return A283474_a(1) - A283474_a(0);
    idx_t j = n - (idx_t)A283479_stern(n);
    return A283474_a(j);
}
