/*
 * A245095  Triangle read by rows: T(n,k) = A006218(k)*A002865(n-k).
 * https://oeis.org/A245095
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A006218(k)*A002865(n-k), read by rows; A006218(k) =
 *            Sum_{j=1..k} floor(k/j), A002865(m) = p(m) - p(m-1), A002865(0)
 *            = 1
 * Range:     u8 n <= 156, u16 n <= 995, u32 n <= 8139, u64 n <= 11325,
 *            u128 n <= 11325, big any n
 * Validated: full, pass, 11325 terms through n = 11325 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t divsum_cnt(idx_t c) {
    seq_t s = 0;
    for (idx_t j = 1; j <= c; j++) s += (seq_t)(c / j);
    return s;
}

static seq_t nonone_parts(idx_t m) {
    if (m == 0) return 1;
    seq_t *p = mem_new(seq_t, (size_t)(m + 1));
    p[0] = 1;
    for (idx_t i = 1; i <= m; i++) {
        seq_t pos = 0, neg = 0;
        for (idx_t k = 1;; k++) {
            idx_t g1 = k * (3 * k - 1) / 2;
            if (g1 > i) break;
            idx_t g2 = k * (3 * k + 1) / 2;
            if (k & 1) {
                pos += p[i - g1];
                if (g2 <= i) pos += p[i - g2];
            } else {
                neg += p[i - g1];
                if (g2 <= i) neg += p[i - g2];
            }
        }
        p[i] = pos - neg;
    }
    seq_t res = p[m] - p[m - 1];
    mem_free(p);
    return res;
}

seq_t a(idx_t n) {
    idx_t r = 0, sum = 0;
    while (sum + (r + 1) < n) {
        r++;
        sum += r;
    }
    r++;
    idx_t c = n - sum;
    return divsum_cnt(c) * nonone_parts(r - c);
}
