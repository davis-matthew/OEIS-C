/*
 * A369029  Exponential of Mangoldt function permuted by A253565.
 * https://oeis.org/A369029
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A014963(A253565(n)); computed from the prime exponent
 *            vector of A253565(n): a(n) = p if exactly one prime p divides
 *            it, else 1 (a(0) = 1)
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static const unsigned A369029_primes[] = {
    2U,   3U,   5U,   7U,  11U, 13U, 17U, 19U, 23U, 29U,
   31U,  37U,  41U,  43U,  47U, 53U, 59U, 61U, 67U, 71U,
   73U,  79U,  83U,  89U,  97U,101U,103U,107U,109U,113U,
  127U,131U,137U,139U,149U,151U,157U,163U,167U,173U,
  179U,181U,191U,193U,197U,199U,211U,223U,227U,229U,
  233U,239U,241U,251U,257U,263U,269U,271U,277U,281U,
  283U,293U,307U,311U,313U,317U,331U,337U,347U,349U
};

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;

    int e[70];
    for (int i = 0; i < 70; ++i) e[i] = 0;

    int top = 63;
    while (!((n >> top) & 1)) --top;

    int g = 0;
    e[0] = 1;
    for (int b = top - 1; b >= 0; --b) {
        if ((n >> b) & 1) {
            e[g]++;
        } else {
            e[g]--;
            e[g + 1]++;
            g++;
        }
    }

    int cnt = 0, idx = -1;
    for (int i = 0; i <= g; ++i) {
        if (e[i] != 0) { cnt++; idx = i; }
    }
    if (cnt == 1) return (seq_t)A369029_primes[idx];
    return (seq_t)1;
}
