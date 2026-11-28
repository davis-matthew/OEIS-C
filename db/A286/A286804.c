/*
 * A286804  {000->null}-transform of the Pell word, A171588.
 * https://oeis.org/A286804
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th term of A171588 (fixed point of 0->001, 1->0, built
 *            by iterating the morphism) after deleting every occurrence of
 *            000. Only output whose source position is followed by two more
 *            known symbols is counted, so a 000 cut off at the end of the
 *            prefix is never kept
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>

static char *A286804_word = NULL;
static size_t A286804_wlen = 0;
static char *A286804_out = NULL;
static size_t A286804_olen = 0;   /* number of fully determined output symbols */

static void A286804_rebuild(void)
{
    char *o = (char*)malloc(A286804_wlen + 1);
    size_t i = 0, j = 0, safe = 0;
    if (o == NULL) return;
    while (i < A286804_wlen) {
        if (i + 2 < A286804_wlen && A286804_word[i] == 0 &&
            A286804_word[i+1] == 0 && A286804_word[i+2] == 0) {
            i += 3;
        } else {
            /* symbol at i is determined only if i+2 lies inside the prefix */
            if (i + 2 < A286804_wlen) {
                o[j++] = A286804_word[i];
                safe = j;
            } else {
                break;
            }
            i++;
        }
    }
    free(A286804_out);
    A286804_out = o;
    A286804_olen = safe;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (A286804_word == NULL) {
        A286804_word = (char*)malloc(1);
        if (A286804_word == NULL) return (seq_t)0;
        A286804_word[0] = 0;
        A286804_wlen = 1;
        A286804_rebuild();
    }
    while (A286804_olen < (size_t)n) {
        size_t new_len = 0, i, j = 0;
        char *nw;
        for (i = 0; i < A286804_wlen; ++i)
            new_len += (A286804_word[i] == 0) ? 3 : 1;
        nw = (char*)malloc(new_len);
        if (nw == NULL) return (seq_t)0;
        for (i = 0; i < A286804_wlen; ++i) {
            if (A286804_word[i] == 0) {
                nw[j++] = 0; nw[j++] = 0; nw[j++] = 1;
            } else {
                nw[j++] = 0;
            }
        }
        free(A286804_word);
        A286804_word = nw;
        A286804_wlen = new_len;
        A286804_rebuild();
    }
    return (seq_t)A286804_out[(size_t)n - 1];
}
