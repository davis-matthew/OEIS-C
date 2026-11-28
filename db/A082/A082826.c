/*
 * A082826  {(Product of terms in row n of A082817) - 1} / n.
 * https://oeis.org/A082826
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (prod of row n of A082817 - 1)/n, where row n is built
 *            greedily from unused positive integers: the n-1 smallest unused
 *            numbers coprime to n, then the smallest unused number making the
 *            product == 1 (mod n). The code simulates rows 1..n
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 7, u64 n <= 11, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 14 (2026-11-21)
 * Helpers:   gcd_u64, modinv
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/gcd_u64.h"
#include "../utils/modinv.h"

static unsigned char *used_buf = NULL;
static size_t used_cap = 0;

static void ensure_cap(size_t x)
{
    if (x < used_cap) return;
    size_t nc = used_cap ? used_cap : 1024;
    while (nc <= x) nc *= 2;
    unsigned char *p = (unsigned char *)realloc(used_buf, nc);
    if (!p) abort();
    memset(p + used_cap, 0, nc - used_cap);
    used_buf = p;
    used_cap = nc;
}

seq_t a(idx_t n)
{
    ensure_cap(1024);
    memset(used_buf, 0, used_cap);
    uint64_t low = 1; /* smallest possibly-unused number */
    seq_t prod = 1;
    for (uint64_t k = 1; k <= n; k++) {
        bool target = (k == n);
        uint64_t r = 1 % k;
        uint64_t x = low;
        if (target) prod = 1;
        for (uint64_t c = 0; c + 1 < k; c++) {
            for (;;) {
                ensure_cap((size_t)x);
                if (!used_buf[x] && gcd_u64(x, k) == 1) break;
                x++;
            }
            used_buf[x] = 1;
            r = (r * (x % k)) % k;
            if (target) prod *= (seq_t)x;
            x++;
        }
        uint64_t t = (k == 1) ? 0 : modinv(r, k) % k;
        x = low;
        for (;;) {
            ensure_cap((size_t)x);
            if (!used_buf[x] && x % k == t) break;
            x++;
        }
        used_buf[x] = 1;
        if (target) prod *= (seq_t)x;
        for (;;) {
            ensure_cap((size_t)low);
            if (!used_buf[low]) break;
            low++;
        }
    }
    return (prod - 1) / (seq_t)n;
}
