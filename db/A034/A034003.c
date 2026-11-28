/*
 * A034003  A007890 expanded into single digits.
 * https://oeis.org/A034003
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   concatenate the decimal digits of the terms of A007890
 *            (A007890(1)=1, A007890(n)=describe digits of previous term in
 *            decreasing digit order, count then digit); a(n) is the n-th
 *            digit (0-indexed) of that string
 * Range:     u8 n <= 98, u16 n <= 98, u32 n <= 98, u64 n <= 98, u128 n <= 98,
 *            big any n
 * Validated: partial, pass, 99 terms through n = 98 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A034003_describe(uint64_t num) {
    int cnt[10] = {0};
    while (num > 0) {
        cnt[num % 10]++;
        num /= 10;
    }
    uint64_t result = 0;
    for (int d = 9; d >= 0; d--) {
        int c = cnt[d];
        if (c > 0) {
            int digs[12];
            int k = 0;
            while (c > 0) {
                digs[k++] = c % 10;
                c /= 10;
            }
            while (k > 0) {
                k--;
                result = result * 10 + (uint64_t)digs[k];
            }
            result = result * 10 + (uint64_t)d;
        }
    }
    return result;
}

seq_t a(idx_t n) {
    uint64_t cur = 1;
    uint64_t pos = (uint64_t)n;
    for (;;) {
        int digs[24];
        int len = 0;
        uint64_t t = cur;
        while (t > 0) {
            digs[len++] = (int)(t % 10);
            t /= 10;
        }
        /* digs[len-1] is the most significant digit */
        uint64_t next = A034003_describe(cur);
        if (next == cur) {
            uint64_t p = pos % (uint64_t)len;
            return (seq_t)digs[len - 1 - (int)p];
        }
        if (pos < (uint64_t)len) {
            return (seq_t)digs[len - 1 - (int)pos];
        }
        pos -= (uint64_t)len;
        cur = next;
    }
}
