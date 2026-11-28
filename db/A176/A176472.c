/*
 * A176472  Smallest m for which A064380(m) - A000010(m) = n.
 * https://oeis.org/A176472
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest m >= 2 with A064380(m) - A000010(m) = n, found
 *            by searching m = 2, 3, 4, ... in order. A064380(m) = #{1 <= k <=
 *            m : (v_p(k) AND v_p(m)) = 0 for every prime p | m} (m itself
 *            never qualifies). The count is done by recursing over the primes
 *            of m: the k with v_p(k) = f number H(N/p^f)...
 * Range:     u8 n <= 39, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 977 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static uint64_t A176472_g(uint64_t N, const uint64_t *pr, const unsigned *ex,
                          int i, int r)
{
    if (N == 0) return 0;
    if (i == r) return N;
    uint64_t p = pr[i];
    unsigned e = ex[i];
    uint64_t sum = 0;
    uint64_t pf = 1;
    for (unsigned f = 0; pf <= N; ++f) {
        if ((f & e) == 0) {
            sum += A176472_g(N / pf, pr, ex, i + 1, r)
                 - A176472_g(N / pf / p, pr, ex, i + 1, r);
        }
        if (pf > N / p) break;
        pf *= p;
    }
    return sum;
}

seq_t a(idx_t n)
{
    for (uint64_t m = 2;; ++m) {
        uint64_t pr[20];
        unsigned ex[20];
        int r = 0;
        uint64_t t = m;
        uint64_t ph = 1;
        for (uint64_t p = 2; p <= t / p; ++p) {
            if (t % p == 0) {
                unsigned e = 0;
                while (t % p == 0) { t /= p; ++e; }
                ph *= (p - 1);
                for (unsigned j = 1; j < e; ++j) ph *= p;
                pr[r] = p; ex[r] = e; ++r;
            }
        }
        if (t > 1) {
            ph *= (t - 1);
            pr[r] = t; ex[r] = 1; ++r;
        }
        uint64_t inf = A176472_g(m, pr, ex, 0, r);
        if (inf >= ph && inf - ph == (uint64_t)n) return (seq_t)m;
    }
}
