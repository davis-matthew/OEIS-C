/*
 * A369009  a(n) = A342001(n) - A083345(n).
 * https://oeis.org/A369009
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A342001(n) - A083345(n), where A342001(n) = n'/(n/rad(n))
 *            = Sum_{p^e||n} e*rad(n)/p and A083345(n) = n'/gcd(n,n'), n' =
 *            arithmetic derivative
 * Range:     u8 n <= 95, u16 n <= 12287, u32 n <= 100000, u64 n <= 100000,
 *            u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    if (n <= 1)
        return (seq_t)0;

    seq_t n_seq = (seq_t)n;
    seq_t deriv = 0;   /* n' */
    seq_t rad = 1;
    uint64_t pr[64];
    uint64_t ex[64];
    size_t cnt = 0;

    uint64_t t = (uint64_t)n;
    for (uint64_t p = 2; p <= t / p; ++p) {
        if (t % p == 0) {
            uint64_t e = 0;
            while (t % p == 0) {
                t /= p;
                ++e;
            }
            pr[cnt] = p;
            ex[cnt] = e;
            ++cnt;
        }
    }
    if (t > 1) {
        pr[cnt] = t;
        ex[cnt] = 1;
        ++cnt;
    }

    for (size_t i = 0; i < cnt; ++i) {
        rad *= (seq_t)pr[i];
        deriv += (seq_t)ex[i] * (n_seq / (seq_t)pr[i]);
    }

    seq_t first = 0;   /* A342001 */
    for (size_t i = 0; i < cnt; ++i)
        first += (seq_t)ex[i] * (rad / (seq_t)pr[i]);

    seq_t g = gcd(n_seq, deriv);
    seq_t second = deriv / g;   /* A083345 */

    return first - second;
}
