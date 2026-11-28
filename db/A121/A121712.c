/*
 * A121712  Partial sums of A121711.
 * https://oeis.org/A121712
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A121711(k); A121711 is built by search: the
 *            least unused positive integer c with gcd(s+1,c) > gcd(s,c+1),
 *            where s is the sum of earlier terms, and A121711(1)=1
 * Range:     u8 n <= 21, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static seq_t *ps = NULL;      /* partial sums */
    static bool *used = NULL;
    static size_t ps_cap = 0, used_cap = 0;
    static idx_t computed = 0;
    static seq_t sum = 0;

    if (ps == NULL) {
        ps_cap = 64;
        ps = mem_new(seq_t, ps_cap);
        used_cap = 256;
        used = (bool *)calloc(used_cap, sizeof(bool));
    }
    if ((size_t)n > ps_cap) {
        while (ps_cap < (size_t)n) ps_cap <<= 1;
        ps = mem_resize(seq_t, ps, ps_cap);
    }
    if (n > computed) {
        for (idx_t k = computed + 1; k <= n; ++k) {
            if (k == 1) {
                used[1] = true;
                sum = (seq_t)1;
                ps[0] = sum;
                continue;
            }
            size_t cand = 1;
            for (;;) {
                if (cand >= used_cap) {
                    size_t old = used_cap;
                    used_cap <<= 1;
                    used = (bool *)realloc(used, used_cap * sizeof(bool));
                    for (size_t i = old; i < used_cap; ++i) used[i] = false;
                }
                if (!used[cand]) {
                    seq_t c = (seq_t)cand;
                    seq_t g1 = gcd(sum + (seq_t)1, c);
                    seq_t g2 = gcd(sum, c + (seq_t)1);
                    if (g1 > g2) {
                        used[cand] = true;
                        sum += c;
                        ps[k - 1] = sum;
                        break;
                    }
                }
                ++cand;
            }
        }
        computed = n;
    }
    return ps[n - 1];
}
