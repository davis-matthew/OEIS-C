/*
 * A347126  a(n) = A347129(A276086(n)).
 * https://oeis.org/A347126
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = A347129(A276086(n)). With m = A276086(n) = prod p_i^e_i
 *            (e_i = primorial-base digits of n), A347130(m) =
 *            m*tau(m)*sum(e_i/(2 p_i)), so a(n) = tau(m) * sum_i
 *            e_i*(rad(m)/p_i) / 2
 * Range:     u8 n <= 16, u16 n <= 250, u32 n <= 11550, u64 n <= 11550,
 *            u128 n <= 11550, big any n
 * Validated: full, pass, 11551 terms through n = 11550 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    static const unsigned pr[20] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71};
    unsigned e[20];
    int cnt = 0;
    idx_t r = n;
    for (int k = 0; k < 20; k++) {
        e[k] = 0;
    }
    while (r > 0 && cnt < 20) {
        e[cnt] = (unsigned)(r % pr[cnt]);
        r /= pr[cnt];
        cnt++;
    }

    seq_t rad = 1;
    seq_t tau = 1;
    for (int k = 0; k < cnt; k++) {
        if (e[k] > 0) {
            rad *= (seq_t)pr[k];
            tau *= (seq_t)(e[k] + 1);
        }
    }
    seq_t S = 0;
    for (int k = 0; k < cnt; k++) {
        if (e[k] > 0) {
            S += (seq_t)e[k] * (rad / (seq_t)pr[k]);
        }
    }
    return (tau * S) / 2;
}
