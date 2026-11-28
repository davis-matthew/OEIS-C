/*
 * A391935  Irregular triangle T(n, k) = Sum_{i=1..1+n} (A276086(k) mod
 *          prime(i))*A002110(i-1), with n >= 0, and 0 <= k < A002110(n), read
 *          by rows.
 * https://oeis.org/A391935
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, tabf
 * Formula:   T(n,k) = Sum_{i=1..n+1} (A276086(k) mod prime(i))*A002110(i-1),
 *            0<=k<A002110(n), rows read in order; A276086(k) mod prime(i)
 *            computed from the primorial-base digits of k
 * Range:     u8 n <= 39, u16 n <= 2560, u32 n <= 32588, u64 n <= 32588,
 *            u128 n <= 32588, big any n
 * Validated: full, pass, 32589 terms through n = 32588 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t t935_prime(int k)
{
    static uint64_t pr[32];
    static int cnt = 0;
    while (cnt < k) {
        uint64_t c = cnt ? pr[cnt - 1] + 1 : 2;
        for (;;) {
            bool ok = true;
            for (int i = 0; i < cnt; i++) {
                if (pr[i] * pr[i] > c) break;
                if (c % pr[i] == 0) { ok = false; break; }
            }
            if (ok) break;
            c++;
        }
        pr[cnt++] = c;
    }
    return pr[k - 1];
}

seq_t a(idx_t n)
{
    uint64_t off = (uint64_t)n;
    uint64_t pr = 1;
    int r = 0;
    while (off >= pr) {
        uint64_t p = t935_prime(r + 1);
        off -= pr;
        if (pr > UINT64_MAX / p) break;
        pr *= p;
        r++;
    }
    /* digits of off in primorial base */
    uint64_t dig[32];
    int nd = 0;
    uint64_t k = off;
    while (k > 0) {
        uint64_t p = t935_prime(nd + 1);
        dig[nd++] = k % p;
        k /= p;
    }
    seq_t total = 0;
    seq_t Pm = 1;
    for (int i = 1; i <= r + 1; i++) {
        uint64_t q = t935_prime(i);
        uint64_t res = 1 % q;
        for (int j = 0; j < nd; j++) {
            uint64_t b = t935_prime(j + 1) % q;
            for (uint64_t e = 0; e < dig[j]; e++)
                res = (res * b) % q;
        }
        total += (seq_t)res * Pm;
        Pm *= (seq_t)q;
    }
    return total;
}
