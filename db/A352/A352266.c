/*
 * A352266  Integers that need 8 iterations of the map x->A352172(x) to reach
 *          1.
 * https://oeis.org/A352266
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th integer k>=1 such that iterating x -> A352172(x)
 *            (product of cubes of nonzero digits) first reaches 1 after
 *            exactly 8 steps; found by search with exact big-number
 *            digit-product iteration
 * Range:     u8 n <= 10, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A352266_LIMBS 90
#define A352266_CACHE 2048

static void A352266_mulp(uint32_t *limbs, int *len, uint32_t p, int e, bool *ovf) {
    while (e > 0 && !*ovf) {
        uint64_t m = 1;
        int k = 0;
        while (k < e && m * p <= 1000000000ULL) { m *= p; k++; }
        e -= k;
        uint64_t carry = 0;
        for (int i = 0; i < *len; i++) {
            uint64_t v = (uint64_t)limbs[i] * m + carry;
            limbs[i] = (uint32_t)(v % 1000000000ULL);
            carry = v / 1000000000ULL;
        }
        while (carry) {
            if (*len >= A352266_LIMBS) { *ovf = true; return; }
            limbs[(*len)++] = (uint32_t)(carry % 1000000000ULL);
            carry /= 1000000000ULL;
        }
    }
}

static bool A352266_is8(uint64_t n) {
    unsigned cnt[10];
    for (int i = 0; i < 10; i++) cnt[i] = 0;
    uint64_t t = n;
    while (t > 0) { cnt[t % 10]++; t /= 10; }
    int steps = 0;
    for (;;) {
        bool big = false;
        for (int d = 2; d <= 9; d++) if (cnt[d]) big = true;
        if (!big) return steps + 1 == 8;
        if (steps >= 8) return false;
        int e2 = 3 * cnt[2] + 6 * cnt[4] + 3 * cnt[6] + 9 * cnt[8];
        int e3 = 3 * cnt[3] + 3 * cnt[6] + 6 * cnt[9];
        int e5 = 3 * cnt[5];
        int e7 = 3 * cnt[7];
        uint32_t limbs[A352266_LIMBS];
        int len = 1;
        limbs[0] = 1;
        bool ovf = false;
        A352266_mulp(limbs, &len, 2, e2, &ovf);
        A352266_mulp(limbs, &len, 3, e3, &ovf);
        A352266_mulp(limbs, &len, 5, e5, &ovf);
        A352266_mulp(limbs, &len, 7, e7, &ovf);
        if (ovf) return false;
        for (int i = 0; i < 10; i++) cnt[i] = 0;
        for (int i = 0; i < len; i++) {
            uint32_t v = limbs[i];
            if (i == len - 1) {
                while (v > 0) { cnt[v % 10]++; v /= 10; }
            } else {
                for (int j = 0; j < 9; j++) { cnt[v % 10]++; v /= 10; }
            }
        }
        steps++;
    }
}

static uint64_t A352266_cache[A352266_CACHE];
static idx_t A352266_found = 0;
static uint64_t A352266_next = 1;

seq_t a(idx_t n) {
    while (A352266_found < n && A352266_found < A352266_CACHE) {
        if (A352266_is8(A352266_next))
            A352266_cache[A352266_found++] = A352266_next;
        A352266_next++;
    }
    if (n <= A352266_CACHE) return (seq_t)A352266_cache[n - 1];
    idx_t c = A352266_CACHE;
    uint64_t k = A352266_cache[A352266_CACHE - 1];
    while (c < n) {
        k++;
        if (A352266_is8(k)) c++;
    }
    return (seq_t)k;
}
