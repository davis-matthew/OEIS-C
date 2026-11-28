/*
 * A134743  First differences of A134736.
 * https://oeis.org/A134743
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A134736(n+1) - A134736(n) = gcd(n+1, A134736(n));
 *            A134736(1) = 5, A134736(k) = A134736(k-1) + gcd(k, A134736(k-1))
 * Range:     u8 n <= 100, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

static seq_t *A134743_vals = NULL;   /* A134736(1..len) stored at index 0..len-1 */
static size_t A134743_cap = 0;
static size_t A134743_len = 0;

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;

    size_t need = (size_t)n + 1;
    if (need > A134743_cap) {
        size_t new_cap = A134743_cap ? A134743_cap * 2 : 16;
        if (new_cap < need)
            new_cap = need;
        seq_t *tmp = mem_resize(seq_t, A134743_vals, new_cap);
        if (!tmp)
            return (seq_t)0;
        A134743_vals = tmp;
        A134743_cap = new_cap;
    }

    while (A134743_len < need) {
        size_t i = A134743_len + 1;   /* index of term being computed */
        if (i == 1) {
            A134743_vals[0] = (seq_t)5;
        } else {
            seq_t prev = A134743_vals[i - 2];
            A134743_vals[i - 1] = prev + gcd(prev, (seq_t)i);
        }
        A134743_len = i;
    }

    return A134743_vals[(size_t)n] - A134743_vals[(size_t)n - 1];
}
