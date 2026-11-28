/*
 * A143589  Kolakoski fan based on A000034 with initial row 1.
 * https://oeis.org/A143589
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   rows of a Kolakoski fan. Row 1 = (1). Row r+1 is the sequence
 *            whose run lengths are row r (run lengths read left to right),
 *            with run symbols alternating 1,2,1,2,... (A000034). Row r+1
 *            starts with 1 if r+1 is odd and with 2 if r+1 is even. a(n) =
 *            n-th term of the rows concatenated. Computed by gen...
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>

static unsigned char *A143589_buf = 0;
static size_t A143589_cap = 0, A143589_total = 0, A143589_ps = 0, A143589_pl = 0;
static unsigned long A143589_row = 0;

seq_t a(idx_t n)
{
    if (A143589_buf == 0) {
        A143589_cap = 1024;
        A143589_buf = (unsigned char *)malloc(A143589_cap);
        A143589_buf[0] = 1;
        A143589_total = 1;
        A143589_ps = 0;
        A143589_pl = 1;
        A143589_row = 1;
    }
    while ((idx_t)A143589_total < n) {
        size_t i, newlen = 0;
        for (i = 0; i < A143589_pl; i++) newlen += A143589_buf[A143589_ps + i];
        while (A143589_total + newlen > A143589_cap) {
            A143589_cap *= 2;
            A143589_buf = (unsigned char *)realloc(A143589_buf, A143589_cap);
        }
        unsigned char sym = (((A143589_row + 1) % 2) == 1) ? 1 : 2;
        size_t pos = A143589_total;
        for (i = 0; i < A143589_pl; i++) {
            unsigned char len = A143589_buf[A143589_ps + i];
            unsigned char k;
            for (k = 0; k < len; k++) A143589_buf[pos++] = sym;
            sym = (unsigned char)(3 - sym);
        }
        A143589_ps = A143589_total;
        A143589_pl = newlen;
        A143589_total += newlen;
        A143589_row++;
    }
    return (seq_t)A143589_buf[(size_t)(n - 1)];
}
