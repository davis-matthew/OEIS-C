/*
 * A365426  a(n) = A336466(A163511(n)).
 * https://oeis.org/A365426
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A336466(A163511(n)). A336466 is fully multiplicative with
 *            a(p) = A000265(p-1), and A163511(n) = p(r) * Product_{m=1..r}
 *            p(m)^A163510(n,m), where r = A000120(n). So a(n) = f(p(r)) *
 *            Product_{m=1..r} f(p(m))^A163510(n,m), with f(p) = A000265(p-1)
 *            and a(0) = 1
 * Range:     u8 n <= 142, u16 n <= 1038, u32 n <= 16385, u64 n <= 16385,
 *            u128 n <= 16385, big any n
 * Validated: full, pass, 16386 terms through n = 16385 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A365426_f(uint64_t k)
{
    /* f(k) = odd part of k-1 */
    uint64_t m = k - 1;
    while (m && (m & 1) == 0) m >>= 1;
    return m;
}

static uint64_t A365426_prime(int k)
{
    /* k-th prime (k >= 1), by trial division; k <= 64 */
    int cnt = 0;
    uint64_t c = 1;
    while (cnt < k) {
        ++c;
        bool ok = true;
        for (uint64_t d = 2; d * d <= c; ++d) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) ++cnt;
    }
    return c;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;

    int pos[64];
    int cnt = 0;
    int bitpos = 1;
    idx_t tmp = n;
    while (tmp) {
        if (tmp & 1) pos[cnt++] = bitpos;
        ++bitpos;
        tmp >>= 1;
    }

    seq_t result = (seq_t)A365426_f(A365426_prime(cnt));
    int prev = 0;
    for (int i = 0; i < cnt; ++i) {
        int exp = pos[i] - prev - 1;
        if (exp > 0) {
            seq_t fv = (seq_t)A365426_f(A365426_prime(i + 1));
            for (int e = 0; e < exp; ++e) result *= fv;
        }
        prev = pos[i];
    }
    return result;
}
