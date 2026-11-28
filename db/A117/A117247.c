/*
 * A117247  Numbers missing from A079051.
 * https://oeis.org/A117247
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search/simulation -- a(n) = n-th positive integer not in A079051
 *            (A079051: b(0)=0; b(k)=b(k-1)-floor(sqrt(k)) if positive and
 *            unused, else b(k-1)+floor(sqrt(k)))
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

seq_t a(idx_t n) {
    unsigned long long S = 512;
    for (;;) {
        unsigned long long f = 1;
        while ((f + 1) * (f + 1) <= S) ++f;
        size_t cap = (size_t)(S * (f + 2) + 8);
        unsigned char *mark = (unsigned char *)malloc(cap);
        if (!mark) return (seq_t)0;
        memset(mark, 0, cap);
        unsigned long long cur = 0, root = 1;
        unsigned long long minlate = (unsigned long long)-1;
        mark[0] = 1;
        for (unsigned long long k = 1; k <= S; ++k) {
            while ((root + 1) * (root + 1) <= k) ++root;
            if (cur > root && !mark[cur - root]) cur -= root;
            else cur += root;
            mark[cur] = 1;
            if (k >= S / 2 && cur < minlate) minlate = cur;
        }
        unsigned long long cnt = 0, res = 0;
        bool found = false;
        for (unsigned long long m = 1; m < minlate; ++m) {
            if (!mark[m]) {
                ++cnt;
                if (cnt == (unsigned long long)n) { res = m; found = true; break; }
            }
        }
        free(mark);
        if (found) return (seq_t)res;
        S *= 2;
    }
}
