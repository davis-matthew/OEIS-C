/*
 * A102577  Numbers m such that A100844(m) = 10*m.
 * https://oeis.org/A102577
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m (with a(1)=0) such that A100844(m) = 10*m, i.e. no
 *            k in (m,10m) has k^2 containing m^2 as a decimal substring;
 *            found by search
 * Range:     u8 n <= 68, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <string.h>
#include <stdio.h>

static void A102577_str(unsigned long long v, char *buf)
{
    char t[40];
    int p = 0;
    if (v == 0) { buf[0] = '0'; buf[1] = 0; return; }
    while (v) { t[p++] = (char)('0' + v % 10); v /= 10; }
    for (int i = 0; i < p; i++) buf[i] = t[p - 1 - i];
    buf[p] = 0;
}

static int A102577_is_term(unsigned long long m)
{
    char ms[40], ks[40];
    A102577_str(m * m, ms);
    for (unsigned long long k = m + 1; k < 10 * m; k++) {
        A102577_str(k * k, ks);
        if (strstr(ks, ms) != NULL) return 0;
    }
    return 1;
}

seq_t a(idx_t n)
{
    static unsigned long long terms[100000];
    static size_t cnt = 0;
    static unsigned long long next_m = 1;
    if (n == 1) return (seq_t)0;
    size_t idx = (size_t)(n - 2);
    while (cnt <= idx && cnt < 100000) {
        if (A102577_is_term(next_m)) terms[cnt++] = next_m;
        next_m++;
    }
    return (seq_t)terms[idx];
}
