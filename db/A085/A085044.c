/*
 * A085044  Smallest number k such that tau(n) +tau(k) =tau(n+k), or 0 if no
 *          such number exists.
 * https://oeis.org/A085044
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k >= 1 with tau(n) + tau(k) = tau(n+k) (unbounded search)
 * Range:     u8 n <= 35, u16 n <= 575, u32 n <= 25199, u64 n <= 25199,
 *            u128 n <= 25199, big any n
 * Validated: full, pass, 25199 terms through n = 25199 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* growing smallest-prime-factor table sp[0..L] */
static uint32_t *sp = NULL;
static uint64_t L = 0;

static void need(uint64_t x)
{
    if (x <= L) return;
    uint64_t NL = L ? L : 4096;
    while (NL < x) NL *= 2;
    free(sp);
    sp = (uint32_t *)calloc(NL + 1, sizeof(uint32_t));
    for (uint64_t i = 2; i <= NL; i++)
        if (!sp[i])
            for (uint64_t j = i; j <= NL; j += i) if (!sp[j]) sp[j] = (uint32_t)i;
    L = NL;
}

static uint64_t tau(uint64_t x)
{
    uint64_t t = 1;
    while (x > 1) {
        uint64_t p = sp[x], e = 0;
        while (x % p == 0) { x /= p; e++; }
        t *= e + 1;
    }
    return t;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, tn;
    need(N);
    tn = tau(N);
    for (uint64_t k = 1;; k++) {
        need(N + k);
        if (tn + tau(k) == tau(N + k)) return (seq_t)k;
    }
}
