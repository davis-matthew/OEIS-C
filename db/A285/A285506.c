/*
 * A285506  Positions of 1 in A285504; complement of A285505.
 * https://oeis.org/A285506
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 1 in A285504 (1-limiting word of
 *            0->11, 1->0011); computed by generating the word
 * Range:     u8 n <= 159, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    size_t word_len = 2;
    unsigned char *word = (unsigned char *)malloc(word_len);
    word[0] = 1;
    word[1] = 1;

    for (;;) {
        size_t cnt = 0;
        for (size_t i = 0; i < word_len; ++i) {
            if (word[i] == 1) {
                ++cnt;
                if ((idx_t)cnt == n) {
                    free(word);
                    return (seq_t)(i + 1);
                }
            }
        }
        size_t new_len = 0;
        for (size_t i = 0; i < word_len; ++i)
            new_len += (word[i] == 0) ? 8 : 12;
        unsigned char *nw = (unsigned char *)malloc(new_len);
        size_t pos = 0;
        for (size_t i = 0; i < word_len; ++i) {
            if (word[i] == 0) {
                static const unsigned char r0[8] = {0,0,1,1,0,0,1,1};
                for (int k = 0; k < 8; ++k) nw[pos++] = r0[k];
            } else {
                static const unsigned char r1[12] = {1,1,1,1,0,0,1,1,0,0,1,1};
                for (int k = 0; k < 12; ++k) nw[pos++] = r1[k];
            }
        }
        free(word);
        word = nw;
        word_len = new_len;
    }
}
