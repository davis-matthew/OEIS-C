/*
 * A055159  n has distinct digits in ascending order and n=a-b where a has the
 *          digits of n in descending order and b has the digits of n in
 *          another order (a and b perhaps with extra zeros).
 * https://oeis.org/A055159
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  fini, full, base, nonn
 * Formula:   a(n) = A055158(n) - A055157(n); computed by search: for each
 *            digit set S of 1..9 (n = ascending digits), a = descending
 *            digits followed by z extra zeros (z = 0..9), keep n when b = a -
 *            n is a permutation of those digits (leading zeros allowed).
 *            Terms sorted
 * Range:     u8 none, u16 n <= 1, u32 n <= 4, u64 n <= 4, u128 n <= 4,
 *            big any n
 * Validated: partial, pass, 5 terms through n = 4 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

static uint64_t A055159_terms[4096];
static size_t A055159_cnt = 0;
static bool A055159_built = false;

static void A055159_build(void) {
    if (A055159_built) return;
    A055159_cnt = 0;
    for (int mask = 1; mask < 512; ++mask) {
        int cnt[10];
        for (int d = 0; d < 10; ++d) cnt[d] = 0;
        uint64_t desc = 0, asc = 0;
        int k = 0;
        for (int d = 9; d >= 1; --d)
            if (mask & (1 << (d - 1))) { desc = desc * 10 + (uint64_t)d; cnt[d]++; k++; }
        for (int d = 1; d <= 9; ++d)
            if (mask & (1 << (d - 1))) asc = asc * 10 + (uint64_t)d;
        uint64_t a = desc;
        for (int z = 0; z <= 9; ++z) {
            if (k + z > 19) break;
            if (z > 0) a *= 10;
            if (a <= asc) continue;
            uint64_t b = a - asc;
            int c2[10];
            for (int d = 0; d < 10; ++d) c2[d] = 0;
            int len = k + z;
            uint64_t t = b;
            bool ok = true;
            for (int i = 0; i < len; ++i) { c2[t % 10]++; t /= 10; }
            if (t != 0) ok = false;
            if (!ok) continue;
            if (c2[0] != z) continue;
            for (int d = 1; d <= 9; ++d)
                if (c2[d] != cnt[d]) { ok = false; break; }
            if (!ok) continue;
            A055159_terms[A055159_cnt++] = asc;
        }
    }
    for (size_t i = 1; i < A055159_cnt; ++i) {
        uint64_t v = A055159_terms[i];
        size_t j = i;
        while (j > 0 && A055159_terms[j - 1] > v) {
            A055159_terms[j] = A055159_terms[j - 1];
            --j;
        }
        A055159_terms[j] = v;
    }
    A055159_built = true;
}

seq_t a(idx_t n) {
    A055159_build();
    if (n >= (idx_t)A055159_cnt) return (seq_t)0;
    return (seq_t)A055159_terms[(size_t)n];
}
