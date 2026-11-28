/*
 * A099075  Weigh transform of A000960.
 * https://oeis.org/A099075
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^(n+1)] Product_{k in A000960} (1 + x^k), where A000960
 *            is Flavius Josephus's sieve (subset-sum counting after sieving)
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 105 terms through n = 104 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    size_t N = (size_t)n + 1;
    uint32_t *list = (uint32_t *)malloc((N + 1) * sizeof(uint32_t));
    size_t cnt = N;
    size_t i, m, j;
    for (i = 0; i < N; i++) list[i] = (uint32_t)(i + 1);
    for (m = 2; m <= cnt; m++) {
        size_t w = 0;
        for (i = 0; i < cnt; i++) {
            if ((i + 1) % m != 0) list[w++] = list[i];
        }
        cnt = w;
    }
    seq_t *c = mem_new(seq_t, N + 1);
    c[0] = 1;
    for (i = 0; i < cnt; i++) {
        size_t s = (size_t)list[i];
        if (s > N) break;
        for (j = N; j >= s; j--) {
            c[j] += c[j - s];
        }
    }
    seq_t result = c[N];
    mem_free(c);
    free(list);
    return result;
}
