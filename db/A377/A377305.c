/*
 * A377305  Number of times A278603(n) has occurred among the terms of that
 *          sequence so far, i.e. among A278603(0..n).
 * https://oeis.org/A377305
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of k in 0..n with A278603(k) = A278603(n);
 *            A278603(0)=0, A278603(1)=1, d_n = -d_{n-1} if n-1 is prime else
 *            d_{n-1}, A278603(n)=A278603(n-1)+d_n
 * Range:     u8 n <= 85, u16 n <= 85, u32 n <= 85, u64 n <= 85, u128 n <= 85,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 85 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    unsigned char *comp = (unsigned char *)calloc(N + 2, 1);
    uint32_t *cnt = (uint32_t *)calloc(2 * N + 5, sizeof(uint32_t));
    if (!comp || !cnt) abort();
    for (size_t i = 2; i * i <= N + 1; i++)
        if (!comp[i])
            for (size_t j = i * i; j <= N + 1; j += i) comp[j] = 1;

    long long off = (long long)N + 2;
    long long x = 0, d = 1;
    cnt[x + off]++;
    uint32_t res = cnt[x + off];
    if (n >= 1) {
        x = 1;
        d = 1;
        cnt[x + off]++;
        res = cnt[x + off];
        for (size_t i = 2; i <= N; i++) {
            size_t m = i - 1;
            if (m >= 2 && !comp[m]) d = -d;
            x += d;
            cnt[x + off]++;
            res = cnt[x + off];
        }
    }
    free(comp);
    free(cnt);
    return (seq_t)res;
}
