/*
 * A026220  Duplicate of A026215.
 * https://oeis.org/A026220
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A026177(p)/5 where p is the n-th position at which
 *            A026177 has a multiple of 5 (computed by simulating A026177's
 *            L/R placement rule and filtering)
 * Range:     i8 n <= 62, i16 n <= 62, i32 n <= 62, i64 n <= 62, i128 n <= 62,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

static idx_t *A026220_arr = NULL;   /* A026177 values by position */
static idx_t A026220_cap = 0;       /* allocated size */
static idx_t A026220_proc = 1;      /* last i processed */
static idx_t A026220_scan = 0;      /* last position scanned */
static idx_t *A026220_res = NULL;   /* results */
static idx_t A026220_cnt = 0;
static idx_t A026220_rescap = 0;
static idx_t A026220_P = 0;

static void A026220_grow(void)
{
    idx_t P = A026220_P ? A026220_P * 2 : 64;
    idx_t need = 3 * P + 2;
    idx_t *na = (idx_t *)realloc(A026220_arr, need * sizeof(idx_t));
    if (!na) exit(EXIT_FAILURE);
    memset(na + A026220_cap, 0, (need - A026220_cap) * sizeof(idx_t));
    A026220_arr = na;
    A026220_cap = need;
    A026220_P = P;
    A026220_arr[1] = 1;

    for (idx_t i = A026220_proc + 1; i <= 2 * P; ++i) {
        idx_t h = i >> 1;
        idx_t L = i - h;
        idx_t R = i + h;
        if ((i & 1U) || A026220_arr[L] != 0) {
            if (A026220_arr[R] == 0) A026220_arr[R] = i;
        } else {
            if (A026220_arr[L] == 0) A026220_arr[L] = i;
        }
    }
    A026220_proc = 2 * P;

    for (idx_t p = A026220_scan + 1; p <= P; ++p) {
        idx_t v = A026220_arr[p];
        if (v != 0 && v % 5 == 0) {
            if (A026220_cnt >= A026220_rescap) {
                idx_t nc = A026220_rescap ? A026220_rescap * 2 : 64;
                idx_t *nr = (idx_t *)realloc(A026220_res, nc * sizeof(idx_t));
                if (!nr) exit(EXIT_FAILURE);
                A026220_res = nr;
                A026220_rescap = nc;
            }
            A026220_res[A026220_cnt++] = v / 5;
        }
    }
    A026220_scan = P;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (A026220_cnt < n) A026220_grow();
    return (seq_t)A026220_res[n - 1];
}
