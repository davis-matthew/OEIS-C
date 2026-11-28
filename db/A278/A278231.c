/*
 * A278231  Least number with the same prime signature as the n-th number in
 *          Blue-code: a(n) = A046523(A193231(n)).
 * https://oeis.org/A278231
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A046523(A193231(n)); A193231 is the XOR of (x+1)^e over
 *            set bits e of n (GF(2) polynomial), then the least number with
 *            m's prime signature is built by trial-division factoring
 * Range:     u8 n <= 256, u16 n <= 65536, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    static const unsigned pr[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    uint64_t m = 0, mask = 1, t = (uint64_t)n;
    while (t) {
        if (t & 1) m ^= mask;
        mask = (mask << 1) ^ mask;
        t >>= 1;
    }
    int ex[20];
    int cnt = 0;
    uint64_t d;
    for (d = 2; d <= m / d; d++) {
        if (m % d == 0) {
            int e = 0;
            while (m % d == 0) { m /= d; e++; }
            ex[cnt++] = e;
        }
        if (d > 2) d++;   /* after 2 test odd numbers only (d becomes 3,5,7,...) */
    }
    if (m > 1) ex[cnt++] = 1;
    /* sort descending */
    for (int i = 1; i < cnt; i++) {
        int v = ex[i], j = i - 1;
        while (j >= 0 && ex[j] < v) { ex[j + 1] = ex[j]; j--; }
        ex[j + 1] = v;
    }
    seq_t res = 1;
    for (int i = 0; i < cnt; i++) {
        for (int k = 0; k < ex[i]; k++) res *= (seq_t)pr[i];
    }
    return res;
}
