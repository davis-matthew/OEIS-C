/*
 * A342790  Positions of palindromes in A342753.
 * https://oeis.org/A342790
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = position k of the n-th palindromic word w(k) in A342753;
 *            found by search. w(k) = bit(k%3==0) followed by w(child(k)),
 *            child(k)=(k%3==0)?(k-1)/3:(k-1)-(k-1)/3, w(0) empty
 * Range:     u8 n <= 44, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static int A342790_is_pal_word(uint64_t k)
{
    unsigned char b[200];
    int len = 0;
    while (k > 0) {
        uint64_t a = k - 1;
        uint64_t t = a / 3;
        b[len++] = (unsigned char)((k % 3 == 0) ? 1 : 0);
        k = (k % 3 == 0) ? t : (a - t);
    }
    for (int i = 0, j = len - 1; i < j; ++i, --j)
        if (b[i] != b[j]) return 0;
    return 1;
}

static uint64_t *A342790_found = NULL;
static size_t A342790_cnt = 0, A342790_cap = 0;
static uint64_t A342790_next = 1;

seq_t a(idx_t n)
{
    while (A342790_cnt < (size_t)n) {
        if (A342790_is_pal_word(A342790_next)) {
            if (A342790_cnt == A342790_cap) {
                size_t nc = A342790_cap ? A342790_cap * 2 : 256;
                uint64_t *tmp = (uint64_t *)realloc(A342790_found, nc * sizeof(uint64_t));
                if (!tmp) exit(EXIT_FAILURE);
                A342790_found = tmp;
                A342790_cap = nc;
            }
            A342790_found[A342790_cnt++] = A342790_next;
        }
        ++A342790_next;
    }
    return (seq_t)A342790_found[n - 1];
}
