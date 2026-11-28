/*
 * A277824  a(0) = 0; for n >= 1, a(n) = 1 + a(A277815(n)); index of the
 *          column where n is located in array A277710.
 * https://oeis.org/A277824
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(0) = 0; a(n) = 1 + a(A277815(n)); equivalently a(n) = #{1 <= k
 *            <= n : A264977(k) = A264977(n)}, with A264977(0)=0,
 *            A264977(1)=1, A264977(2m)=2*A264977(m), A264977(2m+1)=A264977(m)
 *            XOR A264977(m+1)
 * Range:     u8 n <= 383, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t N = (size_t)n;
    seq_t *v = mem_new(seq_t, N + 3);
    v[0] = 0;
    v[1] = 1;
    for (size_t i = 2; i <= N; i++) {
        size_t m = i >> 1;
        if ((i & 1) == 0) v[i] = 2 * v[m];
        else v[i] = v[m] ^ v[m + 1];
    }
    seq_t cnt = 0;
    for (size_t k = 1; k <= N; k++) {
        if (v[k] == v[N]) cnt++;
    }
    mem_free(v);
    return cnt;
}
