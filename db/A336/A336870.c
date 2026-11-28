/*
 * A336870  Irregular triangle read by rows where T(n,k) is the number of
 *          divisors d of the superprimorial A006939(n) with k prime factors
 *          (counting multiplicity), such that d and A006939(n)/d both have
 *          distinct prime multiplicities.
 * https://oeis.org/A336870
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(m,k) = number of divisors d of A006939(m) = Product_{i=1..m}
 *            prime(i)^(m-i+1) with bigomega(d)=k such that d and A006939(m)/d
 *            both have distinct nonzero exponents (strict prime signature);
 *            row m has m(m+1)/2+1 entries; computed by DFS over exponents
 *            with bitmask pruning
 * Range:     u8 n <= 91, u16 n <= 91, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 92 terms through n = 91 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static void A336870_dfs(uint64_t c, uint64_t m, uint64_t mE, uint64_t mF, uint64_t k, seq_t *cnt) {
    if (c > m) {
        cnt[k]++;
        return;
    }
    /* exponent cap for this prime is c */
    for (uint64_t e = 0; e <= c; e++) {
        uint64_t f = c - e;
        uint64_t nE = mE, nF = mF;
        if (e > 0) {
            if ((mE >> e) & 1) continue;
            nE |= ((uint64_t)1 << e);
        }
        if (f > 0) {
            if ((mF >> f) & 1) continue;
            nF |= ((uint64_t)1 << f);
        }
        A336870_dfs(c + 1, m, nE, nF, k + e, cnt);
    }
}

seq_t a(idx_t n) {
    uint64_t m = 0;
    uint64_t pos = (uint64_t)n;
    for (;;) {
        uint64_t len = m * (m + 1) / 2 + 1;
        if (pos < len) break;
        pos -= len;
        m++;
    }
    uint64_t len = m * (m + 1) / 2 + 1;
    seq_t *cnt = mem_new(seq_t, len);
    A336870_dfs(1, m, 0, 0, 0, cnt);
    seq_t r = cnt[pos];
    mem_free(cnt);
    return r;
}
