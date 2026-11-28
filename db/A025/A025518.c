/*
 * A025518  Least k such that first k terms of A022303 contain n more 2's than
 *          1's.
 * https://oeis.org/A025518
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that (#2's - #1's) among the first k terms
 *            of A022303 equals n; computed by generating A022303
 *            (a(1)=1,a(2)=2,a(3)=1; a(m) = length of run m+2) and recording
 *            first hit times
 * Range:     u8 n <= 3, u16 n <= 39, u32 n <= 39, u64 n <= 39, u128 n <= 39,
 *            big any n
 * Validated: partial, pass, 39 terms through n = 39 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *KS = NULL;
static uint64_t ks_len = 0, ks_cap = 0;
static uint64_t ks_run = 0, ks_rem = 0;
static unsigned char ks_val = 0;
static long long ks_d = 0;
static uint64_t ks_maxd = 0;
static uint64_t *ks_first = NULL;
static uint64_t ks_fcap = 0;

static void ks_push(unsigned char v)
{
    if (ks_len == ks_cap) {
        ks_cap *= 2;
        KS = (unsigned char *)realloc(KS, (size_t)ks_cap);
    }
    KS[ks_len++] = v;
    if (v == 2) ks_d++; else ks_d--;
    if (ks_d > 0 && (uint64_t)ks_d > ks_maxd) {
        ks_maxd = (uint64_t)ks_d;
        if (ks_maxd >= ks_fcap) {
            ks_fcap *= 2;
            ks_first = (uint64_t *)realloc(ks_first, (size_t)(ks_fcap * sizeof(uint64_t)));
        }
        ks_first[ks_maxd] = ks_len;
    }
}

static void ks_init(void)
{
    ks_cap = 1024;
    KS = (unsigned char *)malloc((size_t)ks_cap);
    ks_fcap = 1024;
    ks_first = (uint64_t *)calloc((size_t)ks_fcap, sizeof(uint64_t));
    ks_push(1); ks_push(2); ks_push(1);
    ks_run = 4;
    ks_val = 2;
    ks_rem = KS[1];
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (KS == NULL) ks_init();
    while (ks_maxd < (uint64_t)n) {
        ks_push(ks_val);
        if (--ks_rem == 0) {
            ks_run++;
            ks_val = (ks_run & 1) ? 1 : 2;
            ks_rem = KS[ks_run - 3];
        }
    }
    return (seq_t)ks_first[n];
}
