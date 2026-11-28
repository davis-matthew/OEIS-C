/*
 * A134409  Second differences of A006336.
 * https://oeis.org/A134409
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A006336(k) if n = A001950(k) or (n = A001950(k)+1 and
 *            A001950(k+1)-A001950(k) = 3), else 0, with a(1) = 0; A006336(1)
 *            = 1, A006336(n) = A006336(n-1) + A006336(floor(n/phi))
 * Range:     u8 n <= 46, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   isqrt_u128, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"
#include "../utils/isqrt_u128.h"

static idx_t A001950_wy(idx_t n) {
    unsigned __int128 m = (unsigned __int128)n;
    unsigned __int128 s = isqrt_u128(5 * m * m);
    return (idx_t)(m + (m + s) / 2);
}

static seq_t A006336_a(idx_t n) {
    static seq_t *memo = NULL;
    static idx_t cap = 0, filled = 0;
    if (n < 1) return 0;
    if (n > cap) {
        idx_t nc = n + 100;
        seq_t *nm = mem_new(seq_t, nc);
        for (idx_t i = 0; i < filled; i++) nm[i] = memo[i];
        if (memo) mem_free(memo);
        memo = nm;
        cap = nc;
    }
    while (filled < n) {
        idx_t i = filled + 1;
        if (i == 1) {
            memo[0] = 1;
        } else {
            unsigned __int128 m = (unsigned __int128)i;
            unsigned __int128 s = isqrt_u128(5 * m * m);
            idx_t lower = (idx_t)((m + s) / 2);
            idx_t idx = lower - i;
            if (idx < 1) idx = 1;
            memo[i - 1] = memo[i - 2] + memo[idx - 1];
        }
        filled = i;
    }
    return memo[n - 1];
}

seq_t a(idx_t n) {
    if (n < 2) return 0;
    idx_t lo = 1, hi = n;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo + 1) / 2;
        if (A001950_wy(mid) <= n) lo = mid;
        else hi = mid - 1;
    }
    idx_t k = lo;
    idx_t p = A001950_wy(k);
    idx_t off = n - p;
    if (off == 0) return A006336_a(k);
    if (off == 1) {
        idx_t gap = A001950_wy(k + 1) - p;
        if (gap == 3) return A006336_a(k);
    }
    return 0;
}
