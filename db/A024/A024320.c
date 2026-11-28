/*
 * A024320  a(n) = s(1)*t(n) + s(2)*t(n-1) + ... + s(k)*t(n+1-k), where k =
 *          floor((n+1)/2), s = A023531, t = (1, p(1), p(2), ... ).
 * https://oeis.org/A024320
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=2..floor((n+1)/2), A023531(j)=1} prime(n-j), i.e.
 *            j = m(m+3)/2, m >= 1; a(1)=a(2)=0
 * Range:     u8 n <= 26, u16 n <= 539, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>

static uint64_t *a024320_pr = 0;
static size_t a024320_cnt = 0;

static void a024320_grow(size_t need)
{
    size_t want = need;
    if (want < 2 * a024320_cnt) want = 2 * a024320_cnt;
    if (want < 16) want = 16;
    double c = (double)want;
    uint64_t limit = (uint64_t)(c * (log(c) + log(log(c)))) + 20;
    unsigned char *comp = (unsigned char *)calloc((size_t)limit + 1, 1);
    uint64_t *pr = (uint64_t *)malloc(sizeof(uint64_t) * (want + 1));
    size_t k = 0;
    for (uint64_t i = 2; i <= limit && k < want; i++) {
        if (!comp[i]) {
            pr[k++] = i;
            for (uint64_t j = i * i; j <= limit; j += i) comp[j] = 1;
        }
    }
    free(comp);
    free(a024320_pr);
    a024320_pr = pr;
    a024320_cnt = k;
}

seq_t a(idx_t n)
{
    if (n < 3) return (seq_t)0;
    if (a024320_cnt < (size_t)(n - 2)) a024320_grow((size_t)(n - 2));
    idx_t k = (n + 1) / 2;
    seq_t sum = 0;
    for (idx_t m = 1;; m++) {
        idx_t j = m * (m + 3) / 2;
        if (j > k) break;
        sum += (seq_t)a024320_pr[n - j - 1];
    }
    return sum;
}
