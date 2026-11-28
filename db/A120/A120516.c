/*
 * A120516  a(n) = min{j : A120505(j) = n}.
 * https://oeis.org/A120516
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min{j : A120505(j) = n}, where A120505(1..3) = 1,
 *            A120505(4..5) = k-2, A120505(n) = A120505(n-2-A120505(n-1)) +
 *            A120505(n-3-A120505(n-2)) + A120505(n-4-A120505(n-3)) for n > 5.
 *            Computed by generating A120505 and recording the first index of
 *            each value
 * Range:     u8 none, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static seq_t *vals = NULL;     /* vals[j] = A120505(j) */
    static idx_t *first = NULL;    /* first[v] = least j with A120505(j)=v, 0 if unseen */
    static size_t cap = 0;
    static size_t len = 0;         /* highest index computed */

    if (n == 0) return 0;

    for (;;) {
        if ((uint64_t)n < cap && first[n] != 0)
            return (seq_t)first[n];

        size_t k = len + 1;
        if (k >= cap) {
            size_t nc = cap ? cap * 2 : 1024;
            seq_t *tv = mem_resize(seq_t, vals, nc);
            if (tv == NULL) return 0;
            vals = tv;
            idx_t *tf = (idx_t *)realloc(first, nc * sizeof(idx_t));
            if (tf == NULL) return 0;
            for (size_t i = cap; i < nc; ++i) tf[i] = 0;
            first = tf;
            if (cap == 0) vals[0] = 0;
            cap = nc;
        }

        seq_t v;
        if (k <= 3) v = 1;
        else if (k <= 5) v = (seq_t)(k - 2);
        else {
            size_t i1 = k - 2 - (size_t)vals[k - 1];
            size_t i2 = k - 3 - (size_t)vals[k - 2];
            size_t i3 = k - 4 - (size_t)vals[k - 3];
            v = vals[i1] + vals[i2] + vals[i3];
        }
        vals[k] = v;
        len = k;
        if (v >= 1 && v < (seq_t)cap) {
            size_t vi = (size_t)v;
            if (first[vi] == 0) first[vi] = (idx_t)k;
        }
    }
}
