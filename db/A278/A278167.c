/*
 * A278167  a(n) = number of primes encountered before reaching 0 when
 *          starting from k = ((n+1)^2)-1 and iterating map k -> k -
 *          A002828(k).
 * https://oeis.org/A278167
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of primes among the k visited when iterating k ->
 *            k - A002828(k) from k=(n+1)^2-1 down to 0; computed by sieving
 *            (prime bitset, sum-of-two-squares bitset) then direct iteration
 * Range:     u8 n <= 83, u16 n <= 1751, u32 n <= 6279, u64 n <= 6260,
 *            u128 n <= 6237, big n <= 6203
 * Validated: full, timeout, 6203 terms through n = 6203 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint8_t *A278167_comp = 0;  /* bit set for odd composites */
static uint8_t *A278167_s2 = 0;    /* bit set if sum of two squares */
static uint64_t A278167_cap = 0;

static void A278167_build(uint64_t L) {
    uint64_t x, y, i, j;
    size_t bytes = (size_t)(L / 8 + 2);
    if (A278167_comp) { free(A278167_comp); free(A278167_s2); }
    A278167_comp = (uint8_t *)calloc(bytes, 1);
    A278167_s2 = (uint8_t *)calloc(bytes, 1);
    A278167_cap = L;
    for (i = 3; i * i <= L; i += 2) {
        if (!(A278167_comp[i >> 3] & (1u << (i & 7)))) {
            for (j = i * i; j <= L; j += 2 * i)
                A278167_comp[j >> 3] |= (uint8_t)(1u << (j & 7));
        }
    }
    for (x = 0; x * x <= L; x++) {
        uint64_t xx = x * x;
        for (y = x; xx + y * y <= L; y++) {
            uint64_t v = xx + y * y;
            A278167_s2[v >> 3] |= (uint8_t)(1u << (v & 7));
        }
    }
}

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n;
    uint64_t k = (N + 1) * (N + 1) - 1;
    uint64_t r, cnt = 0;
    if (k > A278167_cap) A278167_build(k);
    r = 0;
    while ((r + 1) * (r + 1) <= k) r++;
    while (k > 0) {
        uint64_t step;
        bool prime;
        while (r * r > k) r--;
        if (k == 2) prime = true;
        else if (k < 2 || (k & 1) == 0) prime = false;
        else prime = !(A278167_comp[k >> 3] & (1u << (k & 7)));
        if (prime) cnt++;
        if (r * r == k) step = 1;
        else if (A278167_s2[k >> 3] & (1u << (k & 7))) step = 2;
        else {
            uint64_t m = k;
            while ((m & 3) == 0) m >>= 2;
            step = ((m & 7) == 7) ? 4 : 3;
        }
        k -= step;
    }
    return (seq_t)cnt;
}
