/*
 * A096072  Numbers whose position is not changed by the rearrangement defined
 *          by A096070; or k such that A096070(k) = k.
 * https://oeis.org/A096072
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A096070(k) = k; computed by generating
 *            A096070 (least unused k making partial sum prime iff position
 *            even) and recording fixed points
 * Range:     u8 n <= 22, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime_u64.h"

seq_t a(idx_t n)
{
    static unsigned char *used = NULL;
    static size_t used_len = 0;
    static size_t len = 0;            /* terms of A096070 generated */
    static size_t low = 1;            /* smallest unused integer */
    static uint64_t sum = 0;
    static size_t *fp = NULL;
    static size_t fcnt = 0, fcap = 0;

    while (fcnt < (size_t)n) {
        size_t c = low;
        size_t pos = len + 1;
        for (;; ++c) {
            if (c >= used_len) {
                size_t nc = used_len == 0 ? 1024 : used_len << 1;
                while (nc <= c) nc <<= 1;
                unsigned char *t = (unsigned char *)realloc(used, nc);
                if (!t) exit(1);
                memset(t + used_len, 0, nc - used_len);
                used = t;
                used_len = nc;
            }
            if (used[c]) continue;
            bool pr = is_prime_u64(sum + (uint64_t)c);
            if ((pos % 2 == 0) ? pr : !pr) break;
        }
        used[c] = 1;
        sum += (uint64_t)c;
        len = pos;
        while (low < used_len && used[low]) ++low;
        if (c == pos) {
            if (fcnt == fcap) {
                size_t nc = fcap == 0 ? 64 : fcap << 1;
                size_t *t = (size_t *)realloc(fp, nc * sizeof(size_t));
                if (!t) exit(1);
                fp = t;
                fcap = nc;
            }
            fp[fcnt++] = pos;
        }
    }
    return (seq_t)fp[(size_t)(n - 1)];
}
