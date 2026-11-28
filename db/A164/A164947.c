/*
 * A164947  Numbers k such that A004090(k)/A060384(k) is an integer.
 * https://oeis.org/A164947
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, more
 * Formula:   a(n) = n-th k >= 1 such that A004090(k) mod A060384(k) = 0;
 *            found by incremental search over Fibonacci numbers held as
 *            base-1e9 limbs
 * Range:     u8 n <= 21, u16 n <= 25, u32 n <= 25, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n) {
    const size_t CAP = 8192;
    uint32_t *x = (uint32_t *)malloc(CAP * sizeof(uint32_t));
    uint32_t *y = (uint32_t *)malloc(CAP * sizeof(uint32_t));
    memset(x, 0, CAP * sizeof(uint32_t));
    memset(y, 0, CAP * sizeof(uint32_t));
    x[0] = 0; /* F(0) */
    y[0] = 1; /* F(1) */
    size_t used = 1;
    idx_t count = 0;
    idx_t k = 1;
    seq_t result = 0;
    for (;;) {
        /* y = F(k) */
        uint64_t ds = 0;
        for (size_t i = 0; i < used; i++) {
            uint32_t v = y[i];
            while (v > 0) { ds += v % 10; v /= 10; }
        }
        uint64_t digits = (uint64_t)(used - 1) * 9;
        {
            uint32_t t = y[used - 1];
            uint64_t d = 0;
            if (t == 0) d = 1;
            while (t > 0) { d++; t /= 10; }
            digits += d;
        }
        if (ds % digits == 0) {
            count++;
            if (count == n) { result = (seq_t)k; break; }
        }
        if (used + 1 >= CAP) break;
        /* advance: x = x + y, swap */
        uint32_t carry = 0;
        for (size_t i = 0; i < used; i++) {
            uint32_t s = x[i] + y[i] + carry;
            if (s >= 1000000000u) { s -= 1000000000u; carry = 1; }
            else carry = 0;
            x[i] = s;
        }
        if (carry) { x[used] = carry; used++; }
        uint32_t *t = x; x = y; y = t;
        k++;
    }
    free(x);
    free(y);
    return result;
}
