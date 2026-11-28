/*
 * A167165  Total distance which n is "catapulted" in the generation of the
 *          Catapult Sequence (A167161).
 * https://oeis.org/A167165
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   simulate the Catapult Sequence A167161: at step s the element at
 *            position s+1 is moved forward by a(s) = arr[s] positions; a(n)
 *            is the total of all distances that the value n is moved before
 *            its position becomes final
 * Range:     u8 n <= 8, u16 n <= 28, u32 n <= 2000, u64 n <= 2000,
 *            u128 n <= 2000, big any n
 * Validated: full, pass, 2001 terms through n = 2000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static uint32_t *cp_arr = NULL;   /* current permutation (positions) */
static uint64_t *cp_dist = NULL;  /* accumulated distance per value */
static unsigned char *cp_fin = NULL; /* value has reached its final place */
static size_t cp_cap = 0;
static uint64_t cp_step = 0;      /* next step to perform */
static int cp_init = 0;

static void cp_ensure(size_t idx)
{
    size_t i, nc;
    if (idx < cp_cap) return;
    nc = (idx + 1) * 2;
    if (nc < 1024) nc = 1024;
    cp_arr = (uint32_t *)realloc(cp_arr, nc * sizeof(uint32_t));
    cp_dist = (uint64_t *)realloc(cp_dist, nc * sizeof(uint64_t));
    cp_fin = (unsigned char *)realloc(cp_fin, nc);
    for (i = cp_cap; i < nc; ++i) {
        cp_arr[i] = (uint32_t)i;
        cp_dist[i] = 0;
        cp_fin[i] = 0;
    }
    cp_cap = nc;
}

static void cp_do_step(void)
{
    size_t s = (size_t)cp_step;
    size_t strength, target;
    uint32_t x;
    cp_ensure(s + 1);
    strength = (size_t)cp_arr[s];
    target = s + 1 + strength;
    cp_ensure(target);
    x = cp_arr[s + 1];
    cp_dist[x] += (uint64_t)strength;
    if (target > s + 1)
        memmove(cp_arr + s + 1, cp_arr + s + 2, (target - s - 1) * sizeof(uint32_t));
    cp_arr[target] = x;
    /* position s+1 is now final */
    cp_fin[cp_arr[s + 1]] = 1;
    cp_step++;
}

seq_t a(idx_t n)
{
    if (!cp_init) {
        cp_init = 1;
        cp_ensure(2);
        cp_fin[cp_arr[0]] = 1;
    }
    for (;;) {
        cp_ensure((size_t)n);
        if (cp_fin[(size_t)n]) break;
        cp_do_step();
    }
    return (seq_t)cp_dist[(size_t)n];
}
