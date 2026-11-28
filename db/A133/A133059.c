/*
 * A133059  Records in A133048.
 * https://oeis.org/A133059
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th record (strict left-to-right maximum) of A133048(m),
 *            m = 0, 1, 2, ...; found by scanning m upward
 * Range:     u8 n <= 18, u16 n <= 29, u32 n <= 48, u64 n <= 88, u128 n <= 88,
 *            big any n
 * Validated: full, pass, 88 terms through n = 88 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A133059_powerback(idx_t m)
{
    int d[24];
    int len = 0;
    if (m == 0) {
        d[len++] = 0;
    } else {
        while (m > 0) {
            d[len++] = (int)(m % 10);
            m /= 10;
        }
    }
    /* digits of the reversed number, most significant first: d[0], d[1], ...
       with leading zeros (trailing zeros of m) dropped */
    int s = 0;
    while (s < len - 1 && d[s] == 0) s++;
    seq_t result = 1;
    int i = s;
    while (i < len) {
        int base = d[i];
        int e = 1;
        if (i + 1 < len) {
            e = d[i + 1];
            i++;
        }
        seq_t p = 1;
        for (int k = 0; k < e; k++) p *= (seq_t)base;
        result *= p;
        i++;
    }
    return result;
}

#define A133059_CAP 512

seq_t a(idx_t n)
{
    static seq_t *rec = 0;
    static idx_t count = 0;
    static idx_t nextm = 0;
    if (rec == 0) {
        rec = mem_new(seq_t, A133059_CAP);
    }
    if (n < 1 || n > A133059_CAP) return 0;
    while (count < n) {
        seq_t v = A133059_powerback(nextm);
        nextm++;
        if (count == 0 || v > rec[count - 1]) {
            rec[count] = v;
            count++;
        }
    }
    return rec[n - 1];
}
