/*
 * A214328  Intersection of A004214 and A018825.
 * https://oeis.org/A214328
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- a(n) = n-th positive integer that is neither a sum of
 *            three nonzero squares nor a sum of two nonzero squares (A004214
 *            ∩ A018825)
 * Range:     u8 n <= 46, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   isqrt_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/isqrt_u64.h"
#include "../utils/mem.h"

static bool A214328_not3(uint64_t n) {
    while (n % 4 == 0) n /= 4;
    if (n % 8 == 7) return true;
    for (uint64_t x = 1; x * x + 2 <= n; x++) {
        for (uint64_t y = x; x * x + y * y + 1 <= n; y++) {
            uint64_t r = n - x * x - y * y;
            uint64_t z = isqrt_u64(r);
            if (z * z == r) return false;
        }
    }
    return true;
}

static bool A214328_not2(uint64_t n) {
    for (uint64_t a = 1; 2 * a * a <= n; a++) {
        uint64_t r = n - a * a;
        uint64_t b = isqrt_u64(r);
        if (b * b == r) return false;
    }
    return true;
}

seq_t a(idx_t n) {
    static seq_t *cache = NULL;
    static idx_t cap = 0, cnt = 0;
    static uint64_t next = 1;
    if (n == 0) return 0;
    if (cache == NULL) {
        cap = 1024;
        cache = mem_new(seq_t, cap);
    }
    while (cnt < n) {
        uint64_t m = next++;
        if (A214328_not2(m) && A214328_not3(m)) {
            if (cnt >= cap) {
                cap *= 2;
                cache = mem_resize(seq_t, cache, cap);
            }
            cache[cnt++] = (seq_t)m;
        }
    }
    return cache[n - 1];
}
