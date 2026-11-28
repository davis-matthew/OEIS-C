/*
 * A187033  Places k where the infinitary phi-function A064380(k) divides the
 *          infinitary sigma-function A049417(k).
 * https://oeis.org/A187033
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   search over k >= 2: k is a term iff A064380(k) divides
 *            A049417(k). A049417(k) = Prod_{p^e || k} Prod_{bit j of e set}
 *            (p^(2^j)+1); A064380(k) = #{1 <= m < k : (v_p(m) & v_p(k)) == 0
 *            for all p | k}, counted exactly by recursion over the prime
 *            factors of k
 * Range:     u8 n <= 12, u16 n <= 23, u32 n <= 28, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 28 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/* count m in [1,M] with (v_p[j](m) & e[j]) == 0 for all j in [i,r) */
static uint64_t A187033_cnt(uint64_t M, int i, int r,
                            const uint64_t *p, const uint64_t *e)
{
    if (M == 0) return 0;
    if (i == r) return M;
    uint64_t s = 0, pf = 1, P = p[i];
    for (uint64_t f = 0;; ++f) {
        if ((f & e[i]) == 0) {
            uint64_t x = M / pf;
            uint64_t y = x / P;   /* = M / (pf*P) */
            s += A187033_cnt(x, i + 1, r, p, e) - A187033_cnt(y, i + 1, r, p, e);
        }
        if (pf > M / P) break;
        pf *= P;
    }
    return s;
}

static bool A187033_ok(uint64_t k)
{
    uint64_t pr[16], ex[16];
    int r = 0;
    uint64_t t = k, sig = 1;
    for (uint64_t q = 2; q * q <= t; ++q) {
        if (t % q == 0) {
            uint64_t e = 0;
            while (t % q == 0) { t /= q; ++e; }
            pr[r] = q; ex[r] = e; ++r;
        }
    }
    if (t > 1) { pr[r] = t; ex[r] = 1; ++r; }
    for (int i = 0; i < r; ++i) {
        uint64_t e = ex[i], pw = pr[i];
        while (e) {
            if (e & 1) sig *= (pw + 1);
            e >>= 1;
            if (e) pw *= pw;
        }
    }
    uint64_t phi = A187033_cnt(k - 1, 0, r, pr, ex);
    if (phi == 0) return false;
    return sig % phi == 0;
}

#define A187033_CACHE 4096

seq_t a(idx_t n)
{
    static uint64_t cache[A187033_CACHE];
    static size_t cnt = 0;
    static uint64_t last = 1;   /* last k examined while filling cache */
    if (n < 1) return 0;
    if (n <= cnt) return (seq_t)cache[n - 1];

    uint64_t k = last;
    size_t c = cnt;
    while (c < n) {
        ++k;
        if (A187033_ok(k)) {
            if (c < A187033_CACHE) {
                cache[c] = k;
                cnt = c + 1;
                last = k;
            }
            ++c;
        }
    }
    return (seq_t)k;
}
