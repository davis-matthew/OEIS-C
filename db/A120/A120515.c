/*
 * A120515  a(n) = min{j : A120504(j) = n}.
 * https://oeis.org/A120515
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min{j : A120504(j) = n}, where A120504(1)=A120504(2)=1,
 *            A120504(3)=2, A120504(4)=3, A120504(j) =
 *            A120504(j-1-A120504(j-1)) + A120504(j-2-A120504(j-2)) +
 *            A120504(j-3-A120504(j-3)) for j>=5; computed by scanning A120504
 *            and recording first occurrences
 * Range:     u8 n <= 50, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    static idx_t *vals = NULL;      /* A120504 values, index 1..cnt */
    static idx_t vcap = 0;
    static idx_t cnt = 0;
    static idx_t *first = NULL;     /* first[v] = min j with A120504(j)=v, 0 if unseen */
    static idx_t fcap = 0;

    while (n >= fcap || first[n] == 0) {
        idx_t j = cnt + 1;
        idx_t v;
        if (j <= 2) v = 1;
        else if (j <= 4) v = j - 1;
        else {
            idx_t p1 = (j - 1) - vals[j - 1];
            idx_t p2 = (j - 2) - vals[j - 2];
            idx_t p3 = (j - 3) - vals[j - 3];
            v = vals[p1] + vals[p2] + vals[p3];
        }
        if (j + 1 > vcap) {
            idx_t nc = vcap ? vcap * 2 : 1024;
            idx_t *t = (idx_t *)realloc(vals, nc * sizeof(idx_t));
            if (!t) abort();
            vals = t;
            vcap = nc;
        }
        vals[j] = v;
        cnt = j;
        if (v >= fcap) {
            idx_t nc = fcap ? fcap : 1024;
            while (nc <= v || nc <= n) nc *= 2;
            idx_t *t = (idx_t *)realloc(first, nc * sizeof(idx_t));
            if (!t) abort();
            for (idx_t i = fcap; i < nc; i++) t[i] = 0;
            first = t;
            fcap = nc;
        }
        if (first[v] == 0) first[v] = j;
        if (n >= fcap) {
            idx_t nc = fcap;
            while (nc <= n) nc *= 2;
            idx_t *t = (idx_t *)realloc(first, nc * sizeof(idx_t));
            if (!t) abort();
            for (idx_t i = fcap; i < nc; i++) t[i] = 0;
            first = t;
            fcap = nc;
        }
    }
    return (seq_t)first[n];
}
