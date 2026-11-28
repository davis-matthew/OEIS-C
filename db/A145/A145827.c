/*
 * A145827  Numbers k such that A145768(k) is a square.
 * https://oeis.org/A145827
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   search: k >= 0 such that A145768(k) = 1^2 xor 2^2 xor ... xor
 *            k^2 is a perfect square (k = 0 gives 0, a square)
 * Range:     u8 n <= 4, u16 n <= 10, u32 n <= 36, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   is_square
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/is_square.h"

static idx_t *A145827_found = NULL;
static size_t A145827_count = 0;
static size_t A145827_cap = 0;
static idx_t A145827_k = 0;      /* last k examined */
static seq_t A145827_x = 0;      /* A145768(A145827_k) */
static int A145827_started = 0;

static void A145827_push(idx_t k)
{
    if (A145827_count == A145827_cap) {
        size_t nc = A145827_cap ? A145827_cap * 2 : 64;
        idx_t *p = (idx_t *)realloc(A145827_found, nc * sizeof(idx_t));
        if (!p) return;
        A145827_found = p;
        A145827_cap = nc;
    }
    A145827_found[A145827_count++] = k;
}

static bool A145827_sq(seq_t x)
{
    if (x == 0) return true;
    return is_square(x);
}

seq_t a(idx_t n)
{
    if (!A145827_started) {
        A145827_started = 1;
        A145827_k = 0;
        A145827_x = 0;
        A145827_push(0);         /* A145768(0) = 0 = 0^2 */
    }
    while (A145827_count < (size_t)n) {
        A145827_k++;
        seq_t sq = (seq_t)A145827_k * (seq_t)A145827_k;
        A145827_x ^= sq;
        if (A145827_sq(A145827_x)) {
            size_t before = A145827_count;
            A145827_push(A145827_k);
            if (A145827_count == before) break; /* allocation failure */
        }
    }
    if ((size_t)n > A145827_count || n == 0) return 0;
    return (seq_t)A145827_found[n - 1];
}
