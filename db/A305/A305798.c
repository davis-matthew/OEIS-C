/*
 * A305798  Dirichlet convolution of A078898 with itself.
 * https://oeis.org/A305798
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} A078898(d)*A078898(n/d), with A078898(1)=1 and
 *            A078898(m) = #{k<=m : lpf(k)=lpf(m)} for m>=2 (computed by an
 *            spf sieve)
 * Range:     u8 n <= 95, u16 n <= 6479, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    size_t N = (size_t)n;
    idx_t *spf = mem_new(idx_t, N + 1);
    idx_t *cnt = mem_new(idx_t, N + 1);
    idx_t *b = mem_new(idx_t, N + 1);
    for (size_t i = 2; i <= N; i++) {
        if (spf[i] == 0) {
            for (size_t j = i; j <= N; j += i)
                if (spf[j] == 0) spf[j] = (idx_t)i;
        }
    }
    b[1] = 1;
    for (size_t i = 2; i <= N; i++) {
        idx_t p = spf[i];
        cnt[p]++;
        b[i] = cnt[p];
    }
    seq_t sum = 0;
    for (size_t d = 1; d <= N; d++) {
        if (N % d == 0) {
            sum += (seq_t)b[d] * (seq_t)b[N / d];
        }
    }
    mem_free(spf);
    mem_free(cnt);
    mem_free(b);
    return sum;
}
