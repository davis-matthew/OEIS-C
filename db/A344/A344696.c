/*
 * A344696  a(n) = sigma(n) / gcd(sigma(n), A001615(n)).
 * https://oeis.org/A344696
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sigma(n) / gcd(sigma(n), psi(n)), psi = Dedekind psi
 *            A001615; both computed multiplicatively from the factorization
 *            of n
 * Range:     u8 n <= 107, u16 n <= 10404, u32 n <= 10404, u64 n <= 10404,
 *            u128 n <= 10404, big any n
 * Validated: full, pass, 10404 terms through n = 10404 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

static seq_t A344696_sigma_psi(idx_t n, seq_t *psi_out)
{
    seq_t sg = 1, ps = 1;
    uint64_t m = (uint64_t)n;
    for (uint64_t p = 2; p * p <= m; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            seq_t s = 1, pw = 1, pp = 1;
            while (m % p == 0) {
                m /= p;
                pp = pw;
                pw *= (seq_t)p;
                s += pw;
            }
            sg *= s;
            ps *= pp * ((seq_t)p + 1);
        }
    }
    if (m > 1) {
        sg *= ((seq_t)m + 1);
        ps *= ((seq_t)m + 1);
    }
    *psi_out = ps;
    return sg;
}

seq_t a(idx_t n)
{
    seq_t psi;
    seq_t sg = A344696_sigma_psi(n, &psi);
    seq_t g = gcd(sg, psi);
    return sg / g;
}
