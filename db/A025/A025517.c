/*
 * A025517  Least k such that first k terms of A022303 contain n more 1's than
 *          2's.
 * https://oeis.org/A025517
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that (#1's - #2's) among the first k terms
 *            of A022303 equals n; computed by generating A022303 and
 *            recording first hits of the running difference (a ±1 walk)
 * Range:     u8 n <= 3, u16 n <= 11, u32 n <= 34, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 34 terms through n = 34 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *Z_s = NULL;
static idx_t Z_len = 0, Z_cap = 0;
static idx_t Z_run = 0, Z_rem = 0;
static unsigned char Z_val = 0;
static long long Z_diff = 0;
static idx_t Z_best = 0;
static idx_t *Z_hit = NULL;
static idx_t Z_hcap = 0;

static void Z_push(unsigned char v)
{
    if (Z_len == Z_cap) {
        Z_cap = Z_cap ? Z_cap * 2 : 1024;
        Z_s = (unsigned char *)realloc(Z_s, (size_t)Z_cap);
    }
    Z_s[Z_len++] = v;
    Z_diff += (v == 1) ? 1 : -1;
    if (Z_diff > 0 && (idx_t)Z_diff > Z_best) {
        Z_best = (idx_t)Z_diff;
        if (Z_best >= Z_hcap) {
            Z_hcap = Z_hcap ? Z_hcap * 2 : 64;
            Z_hit = (idx_t *)realloc(Z_hit, (size_t)Z_hcap * sizeof(idx_t));
        }
        Z_hit[Z_best] = Z_len;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (Z_s == NULL) {
        Z_push(1); Z_push(2); Z_push(1);
        Z_run = 4;
        Z_val = 2;
        Z_rem = (idx_t)Z_s[1];
    }
    while (Z_best < n) {
        Z_push(Z_val);
        if (--Z_rem == 0) {
            ++Z_run;
            Z_val = (Z_run & 1) ? 1 : 2;
            Z_rem = (idx_t)Z_s[Z_run - 3];
        }
    }
    return (seq_t)Z_hit[n];
}
