/*
 * A088117  Let the decimal expansion of n be abcd...; then a(n) = (a*bcd... +
 *          b*acd... + c*abd... + d*abc... + ...) + (ab*cd... + bc*ad... +
 *          cd*ab... + ...) + ... . That is, a(n) = sum over all the digit
 *          strings of the product (number obtained by deleting a digit
 *          string) * (deleted digit string).
 * https://oeis.org/A088117
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  base, easy, nonn
 * Formula:   a(n) = sum over the cyclic digit substrings S of n of length L
 *            <= len/2 of (digits left, in order) * (digits of S, in order);
 *            for L = len/2 each complementary pair is used once (the entry's
 *            example for 12345 includes 15*234, a wrap-around substring)
 * Range:     u8 n <= 157, u16 n <= 10998, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20001 terms through n = 20000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>

/* The old code used contiguous substrings only, which agrees up to 4 digits
   and misses the wrap-around ones from 5 digits on (a(10010) = 2220). */
seq_t a(idx_t n)
{
    unsigned char d[24];
    int len = 0, L, i, k;
    seq_t total = 0;
    unsigned long long t = (unsigned long long)n;
    do { d[len++] = (unsigned char)(t % 10); t /= 10; } while (t);
    for (i = 0; i < len / 2; i++) { unsigned char c = d[i]; d[i] = d[len - 1 - i]; d[len - 1 - i] = c; }
    for (L = 1; L <= len / 2; L++) {
        int starts = (2 * L == len) ? L : len;     /* pairs {S, complement} once */
        for (i = 0; i < starts; i++) {
            seq_t s = 0, r = 0;
            for (k = 0; k < len; k++) {             /* positions in original order */
                int in = (k >= i && k < i + L) || (k < i + L - len);
                if (in) s = s * 10 + (seq_t)d[k];
                else    r = r * 10 + (seq_t)d[k];
            }
            total += s * r;
        }
    }
    return total;
}
