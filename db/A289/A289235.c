/*
 * A289235  Fixed point of the mapping 00->0010, 01->100, 10->000, starting
 *          with 00.
 * https://oeis.org/A289235
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   limit of the iterates of 00 -> 0010, 01 -> 100, 10 -> 000 from "00"
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>

/* Iterates w_{k+1} = image of w_k, read as in the entry's Mathematica
   StringReplace: scanning left to right, a block 00, 01 or 10 is replaced by
   its image; a letter starting "11" (or a final single letter) is copied and
   the scan moves on by one.  a(n) is taken once two consecutive iterates agree
   on their first n letters: the scans of the agreeing prefix coincide, and
   since every replaced block grows (2 -> 3 or 4 letters, and the prefix starts
   with a block) the agreement never shrinks, so those letters are final. */
static const char *IMG[4] = {"0010", "100", "000", ""};   /* blocks 00, 01, 10 (11 is not replaced) */
static unsigned char *cur = NULL, *prv = NULL;
static size_t clen = 0, plen = 0, stable = 0;

static void step(void)
{
    size_t cap = 2 * clen + 4, k = 0;
    unsigned char *nx = (unsigned char *)malloc(cap);
    size_t i = 0;
    while (i < clen) {
        if (i + 1 < clen && !(cur[i] && cur[i + 1])) {
            const char *s = IMG[cur[i] * 2 + cur[i + 1]];
            for (; *s; s++) nx[k++] = (unsigned char)(*s - '0');
            i += 2;
        } else
            nx[k++] = cur[i++];
    }
    free(prv);
    prv = cur; plen = clen;
    cur = nx; clen = k;
    stable = 0;
    while (stable < plen && stable < clen && prv[stable] == cur[stable]) stable++;
}

seq_t a(idx_t n)
{
    if (!cur) { cur = (unsigned char *)calloc(2, 1); clen = 2; step(); }
    while (stable < (size_t)n) step();
    return (seq_t)cur[n - 1];
}
