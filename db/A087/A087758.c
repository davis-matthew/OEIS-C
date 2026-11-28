/*
 * A087758  Index of first occurrence of n in A005229.
 * https://oeis.org/A087758
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that A005229(k) = n, where A005229(1) =
 *            A005229(2) = 1 and A005229(m) = A005229(A005229(m-2)) +
 *            A005229(m - A005229(m-2)) for m > 2; computed by generating
 *            A005229 (nondecreasing) and binary searching
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *s_cache = 0;
static uint64_t s_len = 0; /* s_cache[1..s_len-1] filled */

static int s_extend(uint64_t new_len) {
    if (new_len <= s_len) return 1;
    uint64_t *p = (uint64_t *)realloc(s_cache, (size_t)new_len * sizeof(uint64_t));
    if (!p) return 0;
    s_cache = p;
    uint64_t start = s_len;
    if (start < 3) {
        s_cache[0] = 0;
        s_cache[1] = 1;
        s_cache[2] = 1;
        start = 3;
    }
    for (uint64_t k = start; k < new_len; k++) {
        uint64_t t = s_cache[k - 2];
        s_cache[k] = s_cache[t] + s_cache[k - t];
    }
    s_len = new_len;
    return 1;
}

seq_t a(idx_t n) {
    uint64_t target = (uint64_t)n;
    if (target <= 1) return (seq_t)1;
    if (s_len < 16) s_extend(16);
    while (s_cache[s_len - 1] < target) {
        if (!s_extend(s_len * 2)) return (seq_t)0;
    }
    /* least k with s[k] >= target */
    uint64_t lo = 1, hi = s_len - 1;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (s_cache[mid] >= target) hi = mid;
        else lo = mid + 1;
    }
    return (seq_t)lo;
}
