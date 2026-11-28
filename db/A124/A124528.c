/*
 * A124528  a(n) = Sum_{k=0..n} 2^k*A124526(n,k) for n>=0.
 * https://oeis.org/A124528
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} 2^k*T(n,k), T(n,k) =
 *            A049020(floor(n/2),k)*A049020(floor((n+1)/2),k), A049020(m,k) =
 *            (k+1)*A049020(m-1,k) + A049020(m-1,k-1) +
 *            (k+1)*A049020(m-1,k+1), A049020(0,0)=1
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 15, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t n0 = n / 2;
    idx_t n1 = (n + 1) / 2;
    size_t len = (size_t)n1 + 2;
    seq_t *cur = mem_new(seq_t, len);
    seq_t *nxt = mem_new(seq_t, len);
    seq_t *save = mem_new(seq_t, len);
    cur[0] = 1;
    if (n0 == 0) {
        for (size_t k = 0; k < len; ++k) save[k] = cur[k];
    }
    for (idx_t m = 1; m <= n1; ++m) {
        for (size_t k = 0; k <= (size_t)m; ++k) {
            seq_t t = (seq_t)(k + 1) * cur[k];
            if (k > 0) t += cur[k - 1];
            t += (seq_t)(k + 1) * cur[k + 1];
            nxt[k] = t;
        }
        nxt[(size_t)m + 1] = 0;
        seq_t *tmp = cur; cur = nxt; nxt = tmp;
        if (m == n0) {
            for (size_t k = 0; k < len; ++k) save[k] = cur[k];
        }
    }
    seq_t res = 0;
    seq_t p = 1;
    for (size_t k = 0; k <= (size_t)n0; ++k) {
        res += p * save[k] * cur[k];
        p = p * 2;
    }
    mem_free(cur);
    mem_free(nxt);
    mem_free(save);
    return res;
}
