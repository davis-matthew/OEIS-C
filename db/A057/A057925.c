/*
 * A057925  Position of first occurrence of 2^n in A057923.
 * https://oeis.org/A057925
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = least k with A057923(k) = 2^n; A057923: b(0)=0, b(1)=2,
 *            b(k) = ((b(k-2)|b(k-1))+1) & ~b(k-1); computed by scanning
 *            A057923
 * Range:     u8 n <= 7, u16 n <= 15, u32 n <= 31, u64 n <= 38, u128 n <= 38,
 *            big any n
 * Validated: partial, pass, 39 terms through n = 38 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

#define A057925_CAP 4096

static seq_t *A057925_pos = NULL;   /* position+1 of first occurrence of 2^k, 0 = not yet seen */
static idx_t A057925_i = 1;         /* index of the latest generated term */
static seq_t A057925_prev = 0;      /* A057923(i-1) */
static seq_t A057925_cur = 2;       /* A057923(i)   */

static void A057925_note(seq_t x, idx_t i)
{
    if (x > 0 && (x & (x - 1)) == 0) {
        unsigned k = 0;
        seq_t y = x;
        while (y > 1) { y >>= 1; k++; }
        if (k < A057925_CAP && A057925_pos[k] == 0)
            A057925_pos[k] = (seq_t)i + 1;
    }
}

seq_t a(idx_t n)
{
    if (A057925_pos == NULL) {
        A057925_pos = mem_new(seq_t, A057925_CAP);
        A057925_note((seq_t)0, 0);
        A057925_note(A057925_cur, 1);
    }
    while (n < A057925_CAP && A057925_pos[n] == 0) {
        seq_t nx = ((A057925_prev | A057925_cur) + 1) & ~A057925_cur;
        A057925_prev = A057925_cur;
        A057925_cur = nx;
        A057925_i++;
        A057925_note(nx, A057925_i);
    }
    return A057925_pos[n] - 1;
}
