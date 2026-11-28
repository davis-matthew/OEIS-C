/*
 * A292256  a(n) = A292255(A163511(n)).
 * https://oeis.org/A292256
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A292255(A163511(n)); computed on the prime-exponent
 *            vector of A163511(n), applying A252463 repeatedly, and setting
 *            bit k when the k-th iterate is == 5 or 7 (mod 12)
 * Range:     u8 n <= 1791, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static void a292256_primes(unsigned p[64])
{
    int c = 0;
    unsigned x = 2;
    while (c < 64) {
        int ok = 1;
        for (unsigned d = 2; d * d <= x; d++)
            if (x % d == 0) { ok = 0; break; }
        if (ok) p[c++] = x;
        x++;
    }
}

seq_t a(idx_t n)
{
    unsigned pr[64];
    int e[65];
    int i, cnt = 0, prevb = -1;
    a292256_primes(pr);
    for (i = 0; i < 65; i++) e[i] = 0;
    for (int b = 0; b < 64; b++) {
        if ((n >> b) & 1u) {
            e[cnt] += b - (prevb + 1);
            cnt++;
            prevb = b;
        }
    }
    if (cnt == 0) return (seq_t)0;
    e[cnt - 1] += 1;

    seq_t res = 0;
    seq_t pw = 1;
    for (;;) {
        int any = 0;
        for (i = 0; i < 64; i++) if (e[i]) { any = 1; break; }
        if (!any) break;
        unsigned r = 1;
        for (i = 0; i < 64; i++)
            for (int k = 0; k < e[i]; k++)
                r = (r * (pr[i] % 12)) % 12;
        if (e[0] == 0) {
            if (r == 5 || r == 7) res += pw;
            for (i = 0; i < 64; i++) e[i] = e[i + 1];
            e[64] = 0;
        } else {
            e[0]--;
        }
        pw *= 2;
    }
    return res;
}
