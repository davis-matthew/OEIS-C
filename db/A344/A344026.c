/*
 * A344026  Arithmetic derivative applied to the Doudna sequence: a(n) =
 *          A003415(A005940(1+n)).
 * https://oeis.org/A344026
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = A003415(A005940(1+n)); A005940(1+n) = Prod prime(k)^e_k,
 *            where e_k is the number of 1-bits of n followed by exactly k-1
 *            zeros before the next 1-bit (or the end); the arithmetic
 *            derivative is then built by the product rule (x*y)' = x'*y +
 *            x*y', with (p^e)' = e*p^(e-1)
 * Range:     u8 n <= 56, u16 n <= 495, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8193 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static void A344026_primes(uint32_t *pr, int cnt) {
    int c = 0;
    uint32_t x = 2;
    while (c < cnt) {
        bool ok = true;
        for (int j = 0; j < c; j++) {
            if ((uint32_t)pr[j] * pr[j] > x) break;
            if (x % pr[j] == 0) { ok = false; break; }
        }
        if (ok) pr[c++] = x;
        x++;
    }
}

seq_t a(idx_t n) {
    uint32_t pr[70];
    unsigned e[70];
    A344026_primes(pr, 70);
    for (int i = 0; i < 70; i++) e[i] = 0;

    idx_t m = n;
    int i = 0;
    while (m > 0) {
        if (m & 1) {
            e[i]++;
            m = (m - 1) / 2;
        } else {
            m /= 2;
            i++;
        }
    }

    seq_t d = 0;
    seq_t N = 1;
    for (int k = 0; k < 70; k++) {
        if (e[k] == 0) continue;
        seq_t p = (seq_t)pr[k];
        seq_t pe1 = 1;
        for (unsigned j = 1; j < e[k]; j++) pe1 = pe1 * p;
        seq_t q = pe1 * p;
        seq_t dq = (seq_t)e[k] * pe1;
        d = d * q + N * dq;
        N = N * q;
    }
    return d;
}
