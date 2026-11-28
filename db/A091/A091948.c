/*
 * A091948  Number of values of k, 0 <= k <= n, satisfying A002487(k) =
 *          A002487(n).
 * https://oeis.org/A091948
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = #{k : 0 <= k <= n, A002487(k) = A002487(n)}, with
 *            A002487(0)=0, A002487(1)=1, A002487(2k)=A002487(k),
 *            A002487(2k+1)=A002487(k)+A002487(k+1); computed by direct
 *            counting
 * Range:     u8 n <= 8192, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8193 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    uint32_t *s = (uint32_t *)malloc((N + 2) * sizeof(uint32_t));
    size_t k;
    uint32_t target;
    unsigned long long cnt = 0;
    s[0] = 0;
    s[1] = 1;
    for (k = 2; k <= N + 1; k++) {
        if (k & 1) s[k] = s[k / 2] + s[k / 2 + 1];
        else s[k] = s[k / 2];
    }
    target = s[N];
    for (k = 0; k <= N; k++) {
        if (s[k] == target) cnt++;
    }
    free(s);
    return (seq_t)cnt;
}
