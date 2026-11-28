/*
 * A120435  Triangle read by rows: T(n,k) = lcm(1,2,3,4,...,n)/k (1 <= k <=
 *          n).
 * https://oeis.org/A120435
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = lcm(1..n)/k = Prod_{p <= n} p^(e_p - v_p(k)), p^e_p <= n < p^(e_p+1)
 * Range:     u8 n <= 21, u16 n <= 78, u32 n <= 253, u64 n <= 1081,
 *            u128 n <= 3916, big any n
 * Validated: full, pass, 9870 terms through n = 9870 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* products only: exact mod 2^w in fixed widths */
seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, r = 1;
    while (r * (r + 1) / 2 < N) r++;
    uint64_t k = N - r * (r - 1) / 2;
    seq_t v = 1;
    for (uint64_t p = 2; p <= r; p++) {
        int pr = 1;
        for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
        if (!pr) continue;
        uint64_t e = 0, pe = 1, vk = 0, t = k;
        while (pe <= r / p) { pe *= p; e++; }
        while (t % p == 0) { t /= p; vk++; }
        for (uint64_t i = vk; i < e; i++) v *= (seq_t)p;
    }
    return v;
}
