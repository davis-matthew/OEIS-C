/*
 * A287875  Iterate the map x -> A230625(x) starting at n; sequence gives the
 *          first prime (or 1) that is reached, written in base 2, or -1 if no
 *          prime is ever reached.
 * https://oeis.org/A287875
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, base
 * Formula:   a(n) = binary digits (read as a decimal number) of the first
 *            prime or 1 reached by iterating x -> A230625(x) from n; -1 if
 *            none is reached. Computed by iteration with factoring and cycle
 *            detection
 * Range:     i8 n <= 3, i16 n <= 11, i32 n <= 35, i64 n <= 195, i128 n <= 233,
 *            big n <= 233
 * Validated: full, mismatch, 3931 terms through n = 3931 (2026-11-26)
 * Helpers:   factor_uint64, is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/factor_uint64.h"
#include "../utils/is_prime_u64.h"

static int A287875_bl(uint64_t v)
{
    int l = 0;
    while (v) { l++; v >>= 1; }
    return l;
}

/* A230625 on uint64; returns false on overflow beyond 64 bits */
static bool A287875_step(uint64_t n, uint64_t *out)
{
    if (n == 1) { *out = 1; return true; }
    uint64_t fac[20];
    int ex[20];
    int cnt = 0;
    factor_uint64(n, fac, ex, &cnt);
    for (int i = 1; i < cnt; i++) {
        uint64_t f = fac[i];
        int e = ex[i];
        int j = i - 1;
        while (j >= 0 && fac[j] > f) {
            fac[j + 1] = fac[j];
            ex[j + 1] = ex[j];
            j--;
        }
        fac[j + 1] = f;
        ex[j + 1] = e;
    }
    uint64_t res = 0;
    int total = 0;
    for (int i = 0; i < cnt; i++) {
        int pl = A287875_bl(fac[i]);
        total += pl;
        if (total > 64) return false;
        res = (pl == 64) ? fac[i] : ((res << pl) | fac[i]);
        if (ex[i] > 1) {
            int el = A287875_bl((uint64_t)ex[i]);
            total += el;
            if (total > 64) return false;
            res = (res << el) | (uint64_t)ex[i];
        }
    }
    *out = res;
    return true;
}

seq_t a(idx_t n)
{
    uint64_t hist[600];
    int h = 0;
    uint64_t x = (uint64_t)n;
    for (int step = 0; step < 600; step++) {
        if (x == 1 || is_prime_u64(x)) {
            seq_t r = 0;
            int bits = A287875_bl(x);
            for (int i = bits - 1; i >= 0; i--)
                r = r * 10 + (seq_t)((x >> i) & 1ULL);
            return r;
        }
        for (int i = 0; i < h; i++)
            if (hist[i] == x) return (seq_t)(-1);
        hist[h++] = x;
        uint64_t y;
        if (!A287875_step(x, &y)) return (seq_t)(-1);
        x = y;
    }
    return (seq_t)(-1);
}
