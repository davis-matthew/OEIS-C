/*
 * A171670  Triangle T read by rows : T(n,k)= A007318(n,k)*A005773(n-k).
 * https://oeis.org/A171670
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = C(n,k) * A005773(n-k), 0<=k<=n; a(m) = T(r,k) with m =
 *            r*(r+1)/2 + k. A005773(m) counts Motzkin path prefixes of length
 *            m-1 (a(0)=a(1)=1)
 * Range:     u8 n <= 27, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t A005773_dp(idx_t m) {
    if (m < 2) return 1;
    idx_t L = m - 1, h, s;
    seq_t *cur = mem_new(seq_t, (size_t)(L + 2));
    seq_t *nxt = mem_new(seq_t, (size_t)(L + 2));
    seq_t total = 0;
    cur[0] = 1;
    for (s = 0; s < L; s++) {
        for (h = 0; h <= s + 1 && h <= L; h++) {
            seq_t v = cur[h] + cur[h + 1];
            if (h > 0) v += cur[h - 1];
            nxt[h] = v;
        }
        seq_t *t = cur; cur = nxt; nxt = t;
    }
    for (h = 0; h <= L; h++) total += cur[h];
    mem_free(cur);
    mem_free(nxt);
    return total;
}

static seq_t A007318_binom(idx_t r, idx_t k) {
    if (k > r - k) k = r - k;
    seq_t res = 1;
    for (idx_t i = 0; i < k; i++) {
        res = res * (seq_t)(r - i) / (seq_t)(i + 1);
    }
    return res;
}

seq_t a(idx_t n) {
    idx_t r = 0;
    while (n >= r + 1) {
        n -= r + 1;
        r++;
    }
    idx_t k = n;
    return A007318_binom(r, k) * A005773_dp(r - k);
}
