/*
 * A330690  Number of ways to factor A108951(n) into "Fermi-Dirac primes"
 *          (A050376), where A108951 is fully multiplicative with a(prime(k))
 *          = k-th primorial.
 * https://oeis.org/A330690
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A050377(A108951(n)); with E_j = sum of exponents in n of
 *            primes prime(k), k >= j, a(n) = Product_j f(E_j), where f(0)=1,
 *            f(e) = Sum_{k=0..floor(e/2)} f(k)
 * Range:     u8 n <= 360, u16 n <= 2808, u32 n <= 10201, u64 n <= 10201,
 *            u128 n <= 10201, big any n
 * Validated: full, pass, 10201 terms through n = 10201 (2026-11-26)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime.h"

static seq_t A330690_f[70];
static bool A330690_inited = false;

static void A330690_init(void)
{
    if (A330690_inited) return;
    A330690_inited = true;
    A330690_f[0] = 1;
    for (int e = 1; e < 70; ++e) {
        seq_t s = 0;
        for (int k = 0; k <= e / 2; ++k) s += A330690_f[k];
        A330690_f[e] = s;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    A330690_init();

    idx_t pr[20];
    int ex[20];
    int cnt = 0;
    idx_t t = n;
    for (idx_t p = 2; p * p <= t; ++p) {
        if (t % p == 0) {
            int e = 0;
            while (t % p == 0) { t /= p; ++e; }
            pr[cnt] = p; ex[cnt] = e; ++cnt;
        }
    }
    if (t > 1) { pr[cnt] = t; ex[cnt] = 1; ++cnt; }
    if (cnt == 0) return 1;

    int total = 0;
    for (int i = 0; i < cnt; ++i) total += ex[i];

    seq_t result = 1;
    int idx = 0;
    idx_t P = pr[cnt - 1];
    for (idx_t q = 2; q <= P; ++q) {
        if (!is_prime(q)) continue;
        while (idx < cnt && pr[idx] < q) {
            total -= ex[idx];
            ++idx;
        }
        result *= A330690_f[total];
    }
    return result;
}
