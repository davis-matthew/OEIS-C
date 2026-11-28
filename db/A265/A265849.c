/*
 * A265849  First differences of A006751.
 * https://oeis.org/A265849
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = A006751(n+1) - A006751(n); A006751 is the look-and-say
 *            sequence with A006751(1) = 2
 * Range:     u8 n <= 1, u16 n <= 3, u32 n <= 5, u64 n <= 7, u128 n <= 10,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 12 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>

static char *A265849_step(const char *d, size_t len, size_t *outlen) {
    char *r = (char *)malloc(2 * len + 24);
    size_t nl = 0, j = 0;
    while (j < len) {
        char dg = d[j];
        size_t c = 1;
        while (j + c < len && d[j + c] == dg) c++;
        char tmp[24];
        int t = 0;
        size_t cc = c;
        while (cc) { tmp[t++] = (char)('0' + cc % 10); cc /= 10; }
        while (t) r[nl++] = tmp[--t];
        r[nl++] = dg;
        j += c;
    }
    *outlen = nl;
    return r;
}

static seq_t A265849_val(const char *d, size_t len) {
    seq_t v = 0;
    for (size_t i = 0; i < len; i++) {
        v = v * 10 + (seq_t)(d[i] - '0');
    }
    return v;
}

seq_t a(idx_t n) {
    size_t len = 1;
    char *d = (char *)malloc(2);
    d[0] = '2';
    for (idx_t i = 1; i < n; i++) {
        size_t nl;
        char *nd = A265849_step(d, len, &nl);
        free(d);
        d = nd;
        len = nl;
    }
    seq_t lo = A265849_val(d, len);
    size_t nl;
    char *nd = A265849_step(d, len, &nl);
    seq_t hi = A265849_val(nd, nl);
    free(d);
    free(nd);
    return hi - lo;
}
