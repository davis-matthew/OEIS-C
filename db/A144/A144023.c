/*
 * A144023  INVERT transform of the rabbit sequence, A005614.
 * https://oeis.org/A144023
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A005614(k-1)*a(n-k), a(0) = 1 (INVERT
 *            transform of A005614; a(1)=1, a(2)=1)
 * Range:     u8 n <= 12, u16 n <= 22, u32 n <= 36, u64 n <= 36, u128 n <= 36,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 36 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static int A144023_rabbit(idx_t n) {
    unsigned long long n1 = (unsigned long long)n + 1;
    unsigned long long n2 = (unsigned long long)n + 2;
    return (int)((n2 * 1597ULL) / 2584ULL - (n1 * 1597ULL) / 2584ULL);
}

static seq_t *A144023_cache = 0;
static idx_t A144023_cnt = 0;

seq_t a(idx_t n) {
    if (n >= A144023_cnt) {
        idx_t newcnt = n + 1;
        if (newcnt < 2 * A144023_cnt) newcnt = 2 * A144023_cnt;
        if (newcnt < 64) newcnt = 64;
        A144023_cache = mem_resize(seq_t, A144023_cache, newcnt);
        idx_t start = A144023_cnt;
        if (start == 0) {
            A144023_cache[0] = 1;
            start = 1;
        }
        for (idx_t m = start; m < newcnt; m++) {
            seq_t s = 0;
            for (idx_t k = 1; k <= m; k++) {
                if (A144023_rabbit(k - 1)) s += A144023_cache[m - k];
            }
            A144023_cache[m] = s;
        }
        A144023_cnt = newcnt;
    }
    return A144023_cache[n];
}
