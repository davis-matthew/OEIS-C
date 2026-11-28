/*
 * A133505  Numbers where records occur in A133500.
 * https://oeis.org/A133505
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index m of the n-th strict record of A133500 (powertrain
 *            of m, m>=0); found by scanning m upward and tracking the running
 *            maximum
 * Range:     u8 n <= 14, u16 n <= 20, u32 n <= 41, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: full, pass, 81 terms through n = 81 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A133505_pw(seq_t b, unsigned e)
{
    seq_t r = 1;
    while (e--) r *= b;
    return r;
}

static seq_t A133505_train(idx_t n)
{
    if (n == 0) return 0;
    unsigned char rev[24];
    int d = 0;
    while (n > 0) {
        rev[d++] = (unsigned char)(n % 10);
        n /= 10;
    }
    seq_t result = 1;
    for (int i = 0; i + 1 < d; i += 2)
        result *= A133505_pw((seq_t)rev[d - 1 - i], rev[d - 2 - i]);
    if (d % 2 == 1)
        result *= (seq_t)rev[0];
    return result;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t best = 0;
    for (idx_t m = 0;; m++) {
        seq_t v = A133505_train(m);
        if (m == 0 || v > best) {
            best = v;
            count++;
            if (count == n) return (seq_t)m;
        }
    }
}
