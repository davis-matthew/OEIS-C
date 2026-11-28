/*
 * A031069  Position of n-th 1 in A031067.
 * https://oeis.org/A031069
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 1 in the concatenation of the
 *            base-8 representations of F(2), F(3), F(4), ... (A031067);
 *            computed by bignum Fibonacci iteration
 * Range:     u8 n <= 46, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t* A031069_grow(uint64_t *p, size_t oldcap, size_t newcap)
{
    p = (uint64_t*)realloc(p, newcap * sizeof(uint64_t));
    memset(p + oldcap, 0, (newcap - oldcap) * sizeof(uint64_t));
    return p;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t cap = 16;
    uint64_t *prev = (uint64_t*)calloc(cap, sizeof(uint64_t));
    uint64_t *cur = (uint64_t*)calloc(cap, sizeof(uint64_t));
    size_t len = 1;
    prev[0] = 1; /* F1 */
    cur[0] = 1;  /* F2 */
    idx_t pos = 0;   /* digits before current number */
    idx_t cnt = 0;   /* ones before current number */
    const uint64_t MASK = (1ULL << 30) - 1;
    seq_t result = 0;

    for (;;) {
        /* digits in cur */
        size_t nd = 10 * (len - 1);
        uint64_t top = cur[len - 1];
        while (top) { nd++; top >>= 3; }
        idx_t ones = 0;
        for (size_t i = 0; i < len; i++) {
            uint64_t v = cur[i];
            for (int j = 0; j < 10; j++) {
                if ((v & 7) == 1) ones++;
                v >>= 3;
            }
        }
        if (cnt + ones >= n) {
            idx_t need = n - cnt;
            idx_t seen = 0;
            for (size_t i = len; i-- > 0;) {
                for (int j = 9; j >= 0; j--) {
                    size_t p = 10 * i + (size_t)j;
                    if (p >= nd) continue;
                    if (((cur[i] >> (3 * j)) & 7) == 1) {
                        seen++;
                        if (seen == need) {
                            idx_t msb = (idx_t)(nd - 1 - p);
                            result = (seq_t)(pos + msb + 1);
                            goto done;
                        }
                    }
                }
            }
        }
        cnt += ones;
        pos += nd;

        /* prev = prev + cur, then swap */
        if (len + 2 > cap) {
            size_t nc = cap * 2;
            prev = A031069_grow(prev, cap, nc);
            cur = A031069_grow(cur, cap, nc);
            cap = nc;
        }
        uint64_t carry = 0;
        for (size_t i = 0; i < len; i++) {
            uint64_t s = prev[i] + cur[i] + carry;
            prev[i] = s & MASK;
            carry = s >> 30;
        }
        size_t nl = len;
        if (carry) { prev[len] = carry; nl = len + 1; }
        {
            uint64_t *t = prev; prev = cur; cur = t;
        }
        len = nl;
    }
done:
    free(prev);
    free(cur);
    return result;
}
