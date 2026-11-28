/*
 * A188972  Positions of 1 in A188970; complement of A188971.
 * https://oeis.org/A188972
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A188970(k)=1, where A188970(1)=0,
 *            A188970(k)=A188970((k+3)/4) if k==1 (mod 4), else
 *            1-A188970(k-floor((k+3)/4)); computed by scanning
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static int A188970_val(idx_t k)
{
    int flip = 0;
    while (k > 1) {
        if ((k & 3) == 1) {
            k = (k + 3) >> 2;
        } else {
            k = k - ((k + 3) >> 2);
            flip ^= 1;
        }
    }
    return flip;
}

seq_t a(idx_t n)
{
    static seq_t *pos = NULL;
    static idx_t cnt = 0, cap = 0, next = 1;

    if (n < 1)
        return 0;
    if (n > cap) {
        idx_t nc = cap ? cap : 64;
        while (nc < n) nc *= 2;
        seq_t *np = mem_resize(seq_t, pos, nc);
        if (!np)
            abort();
        pos = np;
        cap = nc;
    }
    while (cnt < n) {
        if (A188970_val(next)) {
            pos[cnt] = (seq_t)next;
            cnt++;
        }
        next++;
    }
    return pos[n - 1];
}
