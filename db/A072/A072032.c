/*
 * A072032  a(n) = gcd(2^n, reverse(2^n)) = gcd(2^n, A004086(2^n)) =
 *          A055483(2^n).
 * https://oeis.org/A072032
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less, base
 * Formula:   a(n) = gcd(2^n, R(2^n)) = 2^min(n, v2(R(2^n))), R the decimal
 *            reversal; 2^n is computed exactly in base 10^9 and R halved
 *            exactly while even
 * Range:     u8 n <= 566, u16 n <= 6293, u32 n <= 31180, u64 n <= 31180,
 *            u128 n <= 31180, big any n
 * Validated: full, pass, 31180 terms through n = 31180 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* gcd(2^n, R) = 2^min(n, v2(R)), R the decimal reversal of 2^n. R mod 2^K is
   fixed by its last K digits (10^K = 0 mod 2^K), which are the first K digits
   of 2^n read backwards; so v2(R) comes from the leading digits of 2^n, taken
   exactly from 2^n kept in base-10^9 limbs (cached, doubled up to n). The old
   code read up to 17 leading digits from powl(), which is not precise
   enough (a(6294) = 2^17). */
static uint32_t *A072032_L = NULL;
static size_t A072032_len = 0, A072032_cap = 0;
static uint64_t A072032_m = 0;   /* A072032_L holds 2^A072032_m */

static void A072032_pow(uint64_t n)
{
    if (!A072032_L || n < A072032_m) {
        A072032_cap = 64;
        free(A072032_L);
        A072032_L = (uint32_t *)malloc(A072032_cap * sizeof(uint32_t));
        if (!A072032_L) exit(EXIT_FAILURE);
        A072032_L[0] = 1; A072032_len = 1; A072032_m = 0;
    }
    while (A072032_m < n) {
        uint32_t carry = 0;
        size_t i;
        for (i = 0; i < A072032_len; i++) {
            uint32_t v = A072032_L[i] * 2 + carry;
            carry = v >= 1000000000u;
            A072032_L[i] = carry ? v - 1000000000u : v;
        }
        if (carry) {
            if (A072032_len == A072032_cap) {
                A072032_cap *= 2;
                A072032_L = (uint32_t *)realloc(A072032_L, A072032_cap * sizeof(uint32_t));
                if (!A072032_L) exit(EXIT_FAILURE);
            }
            A072032_L[A072032_len++] = 1;
        }
        A072032_m++;
    }
}

seq_t a(idx_t n)
{
    char *dig;               /* decimal digits of 2^n, most significant first */
    size_t nd = 0, i, k;
    uint64_t v = 0;
    seq_t r = 1;
    A072032_pow((uint64_t)n);
    dig = (char *)malloc(9 * A072032_len + 1);
    if (!dig) exit(EXIT_FAILURE);
    {
        uint32_t x = A072032_L[A072032_len - 1];
        char t[10];
        int c = 0;
        do { t[c++] = (char)(x % 10); x /= 10; } while (x);
        while (c) dig[nd++] = t[--c];
        for (k = A072032_len - 1; k > 0; k--) {
            uint32_t y = A072032_L[k - 1];
            int j;
            for (j = 8; j >= 0; j--) { dig[nd + (size_t)j] = (char)(y % 10); y /= 10; }
            nd += 9;
        }
    }
    /* R = reversal: its least significant digit is dig[0]. Halve R exactly
       (as a digit string, most significant = dig[nd-1]) while it is even. */
    while (v < (uint64_t)n && dig[0] % 2 == 0) {
        int rem = 0;
        for (i = nd; i-- > 0;) {
            int cur = rem * 10 + dig[i];
            dig[i] = (char)(cur / 2);
            rem = cur % 2;
        }
        v++;
    }
    free(dig);
    for (k = 0; k < v; k++) r *= 2;
    return r;
}
