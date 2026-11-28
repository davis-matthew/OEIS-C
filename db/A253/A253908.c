/*
 * A253908  Partial sums of A072272.
 * https://oeis.org/A253908
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A072272(k), where A072272(0)=1,
 *            A072272(2t)=A072272(t), A072272(4t+1)=5*A072272(t),
 *            A072272(4t+3)=3*A072272(2t+1)+2*A072272(t)
 * Range:     u8 n <= 10, u16 n <= 126, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8193 terms through n = 8192 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *b = mem_new(seq_t, N + 1);
    seq_t sum = 0;
    size_t i;
    if (!b) return 0;
    b[0] = 1;
    sum = 1;
    for (i = 1; i <= N; i++) {
        seq_t v;
        if ((i & 1) == 0) {
            v = b[i >> 1];
        } else if ((i & 3) == 1) {
            v = 5 * b[(i - 1) >> 2];
        } else {
            size_t t = (i - 3) >> 2;
            v = 3 * b[(t << 1) + 1] + 2 * b[t];
        }
        b[i] = v;
        sum += v;
    }
    mem_free(b);
    return sum;
}
