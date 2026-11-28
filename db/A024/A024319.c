/*
 * A024319  a(n) = s(1)*t(n) + s(2)*t(n-1) + ... + s(k)*t(n+1-k), where k =
 *          floor((n+1)/2), s = A023531, t = (Lucas numbers).
 * https://oeis.org/A024319
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..floor((n+1)/2)} A023531(j)*Lucas(n-j+1), where
 *            A023531(j)=1 iff j = m(m+3)/2, Lucas(0)=2, Lucas(1)=1
 * Range:     u8 n <= 12, u16 n <= 23, u32 n <= 46, u64 n <= 92, u128 n <= 184,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t k = (n + 1) / 2;
    idx_t sz = n + 2;
    seq_t *L = mem_new(seq_t, sz);
    L[0] = 2;
    L[1] = 1;
    for (idx_t i = 2; i < sz; i++) L[i] = L[i - 1] + L[i - 2];

    seq_t sum = 0;
    for (idx_t m = 0;; m++) {
        idx_t j = m * (m + 3) / 2;
        if (j > k) break;
        if (j >= 1) sum += L[n - j + 1];
    }
    mem_free(L);
    return sum;
}
