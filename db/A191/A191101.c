/*
 * A191101  Number of regions in a complete but borderless regular polygon.
 * https://oeis.org/A191101
 *
 * Offset:    5    (a(5) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A007678(n) - n, where A007678 is the Poonen-Rubinstein
 *            formula for regions in a regular n-gon with all diagonals drawn
 * Range:     u8 n <= 10, u16 n <= 36, u32 n <= 41, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 41 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>

static seq_t A191101_from_i128(__int128 v)
{
    if (v >= -(__int128)4000000000000000000LL && v <= (__int128)4000000000000000000LL)
        return (seq_t)(long long)v;
    {
        __int128 q = v / ((__int128)1 << 32);
        long long rem = (long long)(v - q * ((__int128)1 << 32));
        return A191101_from_i128(q) * (seq_t)4294967296LL + (seq_t)rem;
    }
}

static const int A191101_dv[10] = {12, 18, 24, 30, 42, 60, 84, 90, 120, 210};
static const int A191101_cf[10] = {49*24, 32*48, 19*48, -36*48, -50*48, -190*48, -78*48, -48*48, -78*48, -48*48};

static seq_t A007678_a(idx_t n) {
    int i;
    if (n <= 2) return 0;
    if (n < ((idx_t)1 << 24)) {
        __int128 m = (__int128)n;
        __int128 t = 2 * (m*m*m*m - 6*m*m*m + 23*m*m - 42*m + 24);
        if (n % 2 == 0) t += -5*m*m*m + 42*m*m - 40*m - 48;
        if (n % 4 == 0) t -= 36*m;
        if (n % 6 == 0) t += 4 * (-53*m*m + 310*m);
        for (i = 0; i < 10; i++)
            if (n % (idx_t)A191101_dv[i] == 0) t += (__int128)A191101_cf[i] * m;
        return A191101_from_i128(t / 48);
    } else {
        seq_t m = (seq_t)n;
        seq_t m2 = m * m, m3 = m2 * m, m4 = m3 * m;
        seq_t P = 2 * (m4 + 23*m2 + 24);
        seq_t N = 2 * (6*m3 + 42*m);
        if (n % 2 == 0) { P += 42*m2; N += 5*m3 + 40*m + 48; }
        if (n % 4 == 0) N += 36*m;
        if (n % 6 == 0) { P += 1240*m; N += 212*m2; }
        for (i = 0; i < 10; i++) {
            if (n % (idx_t)A191101_dv[i] == 0) {
                if (A191101_cf[i] > 0) P += (seq_t)A191101_cf[i] * m;
                else N += (seq_t)(-A191101_cf[i]) * m;
            }
        }
        return (P - N) / 48;
    }
}

seq_t a(idx_t n) {
    return A007678_a(n) - (seq_t)n;
}
