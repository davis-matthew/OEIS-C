/*
 * A230956  Semiprimes k with a semiprime number of syllables in their name in
 *          American English.
 * https://oeis.org/A230956
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, word, easy
 * Formula:   a(n) = n-th k with k in A001358 and A075774(k) in A001358
 *            (search over k)
 * Range:     u8 n <= 38, u16 n <= 5689, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static const unsigned char A230956_units[10] = {2,1,1,1,1,1,1,2,1,1};
static const unsigned char A230956_teens[10] = {1,3,1,2,2,2,2,3,2,2};
static const unsigned char A230956_tens[10]  = {0,0,2,2,2,2,2,3,2,2};
static const unsigned char A230956_scale[5]  = {0,2,3,3,3};

static unsigned A230956_syll(uint64_t n)
{
    unsigned total = 0;
    unsigned grp = 0;
    if (n == 0) return 2;
    while (n > 0) {
        unsigned g = (unsigned)(n % 1000);
        n /= 1000;
        if (g != 0) {
            unsigned h = g / 100, rest = g % 100;
            if (h) total += A230956_units[h] + 2;
            if (rest) {
                if (rest < 10) total += A230956_units[rest];
                else if (rest < 20) total += A230956_teens[rest - 10];
                else {
                    total += A230956_tens[rest / 10];
                    if (rest % 10) total += A230956_units[rest % 10];
                }
            }
            if (grp > 0 && grp < 5) total += A230956_scale[grp];
        }
        ++grp;
    }
    return total;
}

static bool A230956_semiprime(uint64_t num)
{
    int count = 0;
    uint64_t t = num, d;
    while (t % 2 == 0) {
        count++;
        t /= 2;
        if (count > 2) return false;
    }
    for (d = 3; d * d <= t; d += 2) {
        while (t % d == 0) {
            count++;
            t /= d;
            if (count > 2) return false;
        }
    }
    if (t > 1) count++;
    return count == 2;
}

seq_t a(idx_t n)
{
    uint64_t found = 0;
    uint64_t k;
    for (k = 4; ; k++) {
        if (A230956_semiprime(k) && A230956_semiprime((uint64_t)A230956_syll(k))) {
            found++;
            if (found == (uint64_t)n) return (seq_t)k;
        }
    }
}
