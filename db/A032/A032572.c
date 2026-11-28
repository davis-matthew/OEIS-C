/*
 * A032572  Quotient of 'base-20' division described in A032571.
 * https://oeis.org/A032572
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = (decimal digits of k read in base 20) / k, where k =
 *            A032571(n); found by brute-force search over k
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

static bool
A032572_valid(idx_t cand)
{
    if (cand == 0) return false;
    unsigned __int128 val = 0, pw = 1;
    idx_t temp = cand;
    while (temp > 0) {
        unsigned digit = (unsigned)(temp % 10);
        val = (val + (unsigned __int128)digit * pw) % cand;
        pw = (pw * 20) % cand;
        temp /= 10;
    }
    return val == 0;
}

#define A032572_MAX 4096
static idx_t A032572_ks[A032572_MAX];
static idx_t A032572_size = 0;
static idx_t A032572_next = 1;

static seq_t
A032572_quotient(idx_t k)
{
    unsigned char d[24];
    int len = 0;
    idx_t t = k;
    while (t > 0) {
        d[len++] = (unsigned char)(t % 10);
        t /= 10;
    }
    unsigned __int128 v = 0;
    for (int i = len - 1; i >= 0; i--)
        v = v * 20 + d[i];
    return (seq_t)(v / k);
}

seq_t a(idx_t n)
{
    if (n == 0 || n > A032572_MAX) return 0;
    while (A032572_size < n) {
        if (A032572_valid(A032572_next))
            A032572_ks[A032572_size++] = A032572_next;
        ++A032572_next;
    }
    return A032572_quotient(A032572_ks[n - 1]);
}
