/*
 * A080905  Sequence of run lengths in first differences of A080900.
 * https://oeis.org/A080905
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   simulate A080900 (a(1)=1; a(k)=a(k-1)-2 if k already occurred,
 *            else a(k-1)+5); a(n) = length of the n-th maximal run of equal
 *            first differences
 * Range:     u8 n <= 102526, u16 n <= 102526, u32 n <= 102526,
 *            u64 n <= 102526, u128 n <= 102526, big any n
 * Validated: full, pass, 102526 terms through n = 102526 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    uint64_t cap = 1024;
    unsigned char *seen = (unsigned char *)calloc((size_t)cap, 1);
    if (!seen) abort();
    uint64_t cur = 1;
    seen[1] = 1;
    uint64_t runlen = 0;
    int lasttype = 0;
    idx_t runs = 0;
    for (uint64_t i = 2;; i++) {
        uint64_t need = i > cur + 5 ? i : cur + 5;
        if (need >= cap) {
            uint64_t ncap = cap;
            while (ncap <= need) ncap <<= 1;
            unsigned char *p = (unsigned char *)realloc(seen, (size_t)ncap);
            if (!p) abort();
            memset(p + cap, 0, (size_t)(ncap - cap));
            seen = p;
            cap = ncap;
        }
        int type = seen[i] ? 1 : 0;
        cur = type ? cur - 2 : cur + 5;
        seen[cur] = 1;
        if (runlen == 0) {
            lasttype = type;
            runlen = 1;
        } else if (type == lasttype) {
            runlen++;
        } else {
            runs++;
            if (runs == n) {
                free(seen);
                return (seq_t)runlen;
            }
            lasttype = type;
            runlen = 1;
        }
    }
}
