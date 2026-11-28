/*
 * A036977  Primes arising in A036976.
 * https://oeis.org/A036977
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = the prime formed by inserting a 1 before each digit of
 *            the (n-1)-th number of A036976 (search over k=1,2,...: k such
 *            that "1d1 1d2 ..." is prime)
 * Range:     u8 n <= 4, u16 n <= 13, u32 n <= 34, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 34 terms through n = 34 (2026-11-21)
 * Helpers:   is_prime_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"
#include "../utils/is_prime_seq.h"

seq_t a(idx_t n)
{
    static seq_t *terms = NULL;
    static idx_t size = 0;
    static idx_t capacity = 0;
    static idx_t next_candidate = 1;

    while (size < n) {
        idx_t k = next_candidate++;
        unsigned char last = (unsigned char)(k % 10);
        if (!(last == 1 || last == 3 || last == 7 || last == 9)) continue;

        unsigned char digits[24];
        int len = 0;
        idx_t t = k;
        while (t) {
            digits[len++] = (unsigned char)(t % 10);
            t /= 10;
        }
        seq_t ins = 0;
        for (int i = len; i-- > 0; ) {
            ins = ins * 100 + (seq_t)(10 + digits[i]);
        }
        if (is_prime_seq(ins)) {
            if (size == capacity) {
                capacity = capacity ? capacity * 2 : 8;
                terms = mem_resize(seq_t, terms, capacity);
            }
            terms[size++] = ins;
        }
    }
    return terms[n - 1];
}
