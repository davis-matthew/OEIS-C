/*
 * A268045  Least number k > 1 such that C(n+k,n) is squarefree.
 * https://oeis.org/A268045
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k > 1 with C(n+k, n) squarefree: by Kummer, for
 *            every prime p the addition n + k in base p has at most one carry
 *            (only p with p^2 <= n + k can give two)
 * Range:     u8 n <= 46, u16 n <= 214, u32 n <= 477, u64 n <= 477,
 *            u128 n <= 477, big any n
 * Validated: full, pass, 478 terms through n = 477 (2026-11-24)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The old code factored n + k with a smallest-prime-factor table up to
   2*10^6 and divided by zero past it (a(241) = 4949505). */
static int A268045_carries_ok(uint64_t x, uint64_t y, uint64_t p)
{
    int c = 0, carry = 0;
    while (x || y || carry) {
        uint64_t s = x % p + y % p + (uint64_t)carry;
        carry = s >= p;
        c += carry;
        if (c > 1) return 0;
        x /= p; y /= p;
    }
    return 1;
}

static int A268045_isprime_small(uint64_t p)
{
    uint64_t d;
    if (p < 2) return 0;
    for (d = 2; d * d <= p; d++) if (p % d == 0) return 0;
    return 1;
}

seq_t a(idx_t n)
{
    static uint64_t pr[4096];
    static uint64_t np = 0, top = 1;          /* primes <= top are in pr */
    uint64_t N = (uint64_t)n, k;
    for (k = 2;; k++) {
        uint64_t s = N + k, i;
        int ok = 1;
        while ((top + 1) * (top + 1) <= s) {  /* extend to sqrt(s) */
            top++;
            if (A268045_isprime_small(top)) {
                if (np == sizeof pr / sizeof pr[0]) break;
                pr[np++] = top;
            }
        }
        for (i = 0; i < np && pr[i] * pr[i] <= s; i++)
            if (!A268045_carries_ok(N, k, pr[i])) { ok = 0; break; }
        if (ok) return (seq_t)k;
    }
}
