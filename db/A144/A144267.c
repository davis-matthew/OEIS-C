/*
 * A144267  Partition number array, called M32(-4), related to A011801(n,m)=
 *          |S2(-4;n,m)| ( generalized Stirling triangle).
 * https://oeis.org/A144267
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, tabf
 * Formula:   a(n,k) = n!/Product_{j=1..n} (e(n,k,j)! * j!^e(n,k,j)) *
 *            Product_{j=1..n} |S2(-4,j,1)|^e(n,k,j), with |S2(-4,j,1)| =
 *            Product_{i=0..j-2} (5*i+4) (A008546(j-1)), the k-th partition of
 *            n taken in Abramowitz-Stegun order (by number of parts, then
 *            parts ascending, lexicographic)
 * Range:     u8 n <= 6, u16 n <= 18, u32 n <= 46, u64 n <= 46, u128 n <= 46,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 46 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t A144267_binom(int n, int k)
{
    seq_t res = 1;
    int i;
    if (k < 0 || k > n) return 0;
    if (k > n - k) k = n - k;
    for (i = 1; i <= k; i++)
        res = res * (seq_t)(n - k + i) / (seq_t)i;
    return res;
}

static unsigned long long A144267_counter;

/* generate partitions with exactly m parts, nondecreasing, in lexicographic order */
static int A144267_fill(int *parts, int pos, int m, int minv, int rem)
{
    int v;
    if (pos == m - 1) {
        if (rem < minv) return 0;
        parts[pos] = rem;
        A144267_counter--;
        return A144267_counter == 0;
    }
    for (v = minv; v * (m - pos) <= rem; v++) {
        parts[pos] = v;
        if (A144267_fill(parts, pos + 1, m, v, rem - v)) return 1;
    }
    return 0;
}

seq_t a(idx_t n)
{
    static unsigned long long pc[201];
    static int init = 0;
    int r, i, j, m, found = 0;
    unsigned long long k;
    int *p;
    seq_t result;

    if (!init) {
        int c, s;
        for (s = 0; s <= 200; s++) pc[s] = 0;
        pc[0] = 1;
        for (c = 1; c <= 200; c++)
            for (s = c; s <= 200; s++) pc[s] += pc[s - c];
        init = 1;
    }

    k = (unsigned long long)n;
    r = 1;
    while (r < 200 && k > pc[r]) {
        k -= pc[r];
        r++;
    }

    p = (int *)malloc(sizeof(int) * (size_t)(r + 1));
    A144267_counter = k;
    for (m = 1; m <= r; m++) {
        if (A144267_fill(p, 0, m, 1, r)) { found = 1; break; }
    }
    if (!found) { free(p); return 0; }

    /* p[0..m-1] nondecreasing; group equal parts */
    result = 1;
    {
        int remaining = r;
        i = 0;
        while (i < m) {
            int part = p[i];
            int e = 0;
            seq_t f = 1;
            while (i < m && p[i] == part) { e++; i++; }
            result *= A144267_binom(remaining, e * part);
            remaining -= e * part;
            for (j = 1; j <= e; j++)
                result *= A144267_binom(j * part - 1, part - 1);
            for (j = 0; j <= part - 2; j++) f *= (seq_t)(5 * j + 4);
            for (j = 0; j < e; j++) result *= f;
        }
    }
    free(p);
    return result;
}
