/*
 * A277814  a(n) = number of zeros in A277815[0..n].
 * https://oeis.org/A277814
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of k in 1..n with A277815(k) = 0, i.e. the number
 *            of k in 1..n whose A264977(k) value has not appeared at any
 *            smaller index; A264977(0)=0, A264977(1)=1,
 *            A264977(2m)=2*A264977(m), A264977(2m+1)=A264977(m) XOR
 *            A264977(m+1). Computed by a sieve over k = 0..n with a "seen"
 *            bitmap (A2649...
 * Range:     u8 n <= 1079, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t N = (size_t)n;
    uint64_t *v = (uint64_t *)malloc((N + 2) * sizeof(uint64_t));
    size_t lim = 2 * N + 4;
    unsigned char *seen = (unsigned char *)calloc(lim, 1);
    v[0] = 0;
    v[1] = 1;
    seen[0] = 1;
    size_t cnt = 0;
    for (size_t i = 1; i <= N; i++) {
        if (i >= 2) {
            size_t m = i >> 1;
            if ((i & 1) == 0) v[i] = 2 * v[m];
            else v[i] = v[m] ^ v[m + 1];
        }
        size_t x = (size_t)v[i];
        if (!seen[x]) { seen[x] = 1; cnt++; }
    }
    free(v);
    free(seen);
    seq_t r = 0;
    r += (seq_t)0;
    {
        size_t c = cnt;
        seq_t res = 0;
        seq_t pw = 1;
        while (c > 0) {
            if (c & 1) res += pw;
            pw = pw * 2;
            c >>= 1;
        }
        r = res;
    }
    return r;
}
