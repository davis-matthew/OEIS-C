/*
 * A205854  s(k)-s(j), where the pairs (k,j) are given by A205852 and A205853,
 *          and s(k) denotes the (k+1)-st Fibonacci number.
 * https://oeis.org/A205854
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = s(k)-s(j) = F(k+1)-F(j+1), where (k,j) is the n-th pair
 *            with 1<=j<k and F(k+1) == F(j+1) (mod 5), ordered by k then j;
 *            found by direct search
 * Range:     u8 n <= 11, u16 n <= 42, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 42 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

static int A205854_res(idx_t i)
{
    static int tab[20];
    static int init = 0;
    if (!init) {
        int f0 = 0, f1 = 1;
        for (int t = 0; t < 20; t++) {
            tab[t] = f1; /* F(t+1) mod 5 */
            int x = (f0 + f1) % 5;
            f0 = f1;
            f1 = x;
        }
        init = 1;
    }
    return tab[(int)(i % 20)];
}

seq_t a(idx_t n)
{
    idx_t count[5] = {0, 0, 0, 0, 0};
    idx_t cumulative = 0;
    idx_t k = 1, j = 1;
    for (k = 1; ; ++k) {
        int r = A205854_res(k);
        idx_t occ = count[r];
        if (occ > 0 && cumulative + occ >= n) {
            idx_t m = n - cumulative;
            idx_t seen = 0;
            for (j = 1; j < k; ++j) {
                if (A205854_res(j) == r) {
                    ++seen;
                    if (seen == m) break;
                }
            }
            break;
        }
        cumulative += occ;
        count[r]++;
    }
    /* F(0)=0, F(1)=1; need F(k+1) and F(j+1) */
    size_t sz = (size_t)k + 2;
    seq_t *f = mem_new(seq_t, sz);
    f[0] = 0;
    f[1] = 1;
    for (size_t i = 2; i < sz; ++i) f[i] = f[i - 1] + f[i - 2];
    seq_t res = f[(size_t)k + 1] - f[(size_t)j + 1];
    mem_free(f);
    return res;
}
