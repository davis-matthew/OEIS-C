/*
 * A085611  Difference between A007678(2n)/(2n) and (n-1)^2.
 * https://oeis.org/A085611
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007678(2*n)/(2*n) - (n-1)^2, where, with m = 2n and d_k
 *            = [k | m], 48*A007678(m)/m = 2m^3 - 17m^2 + 88m - 124 - 36*d_4 +
 *            (-212m + 1240)*d_6 + 1176*d_12 + 1536*d_18 + 912*d_24 -
 *            1728*d_30 - 2400*d_42 - 9120*d_60 - 3744*d_84 - 2304*d_90 -
 *            3744*d_120 - 2304*d_210 (m >= 4)
 * Range:     u8 n <= 12, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>

static const int A085611_dv[10] = {12, 18, 24, 30, 42, 60, 84, 90, 120, 210};
static const int A085611_cf[10] = {49*24, 32*48, 19*48, -36*48, -50*48, -190*48, -78*48, -48*48, -78*48, -48*48};

seq_t a(idx_t n) {
    int i;
    idx_t N;
    if (n <= 1) return 0;
    N = 2 * n;
    if (n < ((idx_t)1 << 20)) {
        long long m = (long long)N;
        long long t = 2*m*m*m - 17*m*m + 88*m - 124;
        long long k = (long long)n - 1;
        if (N % 4 == 0) t -= 36;
        if (N % 6 == 0) t += -212*m + 1240;
        for (i = 0; i < 10; i++)
            if (N % (idx_t)A085611_dv[i] == 0) t += A085611_cf[i];
        return (seq_t)(t / 48 - k * k);
    } else {
        seq_t m = (seq_t)N;
        seq_t P = 2 * m * m * m + 88 * m;
        seq_t Q = 17 * m * m + 124;
        seq_t r, k;
        if (N % 4 == 0) Q += 36;
        if (N % 6 == 0) { P += 1240; Q += 212 * m; }
        for (i = 0; i < 10; i++) {
            if (N % (idx_t)A085611_dv[i] == 0) {
                if (A085611_cf[i] > 0) P += (seq_t)A085611_cf[i];
                else Q += (seq_t)(-A085611_cf[i]);
            }
        }
        r = (P - Q) / 48;
        k = (seq_t)n - 1;
        return r - k * k;
    }
}
