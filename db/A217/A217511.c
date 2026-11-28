/*
 * A217511  Theta series of hexagonal diamond or Lonsdaleite net with respect
 *          to an atom.
 * https://oeis.org/A217511
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, changed
 * Formula:   a(n) = sum over layers m of [16m^2 + P_m = n] + [(4m+3)^2 + P_m
 *            = n], where P_m = 24*(i^2+ij+j^2) for even m and 8*s with
 *            (x,y)==(1,1) mod 3, x^2+xy+y^2=3s for odd m (direct lattice
 *            count; n = 9*d^2, bond length d)
 * Range:     u8 n <= 1000, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static long long lons_isqrt(long long x) {
    if (x < 2) return x < 0 ? -1 : x;
    long long r = (long long)__builtin_sqrtl((long double)x);
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

static long long lons_mod3(long long v) {
    long long r = v % 3;
    return r < 0 ? r + 3 : r;
}

/* # (i,j) with i^2+ij+j^2 = q */
static long long lons_cntB(long long q) {
    if (q == 0) return 1;
    long long cnt = 0, L = lons_isqrt(4 * q / 3) + 1;
    for (long long i = -L; i <= L; i++) {
        long long D = 4 * q - 3 * i * i;
        if (D < 0) continue;
        long long s = lons_isqrt(D);
        if (s * s != D) continue;
        if (((s - i) % 2) != 0) continue;
        cnt += (s == 0) ? 1 : 2;
    }
    return cnt;
}

/* # (x,y), x==y==1 mod 3, x^2+xy+y^2 = 3s */
static long long lons_cntA(long long s) {
    long long cnt = 0, L = lons_isqrt(4 * s) + 2;
    for (long long x = -L; x <= L; x++) {
        if (lons_mod3(x) != 1) continue;
        long long D = 12 * s - 3 * x * x;
        if (D < 0) continue;
        long long t = lons_isqrt(D);
        if (t * t != D) continue;
        if (((t - x) % 2) != 0) continue;
        long long y1 = (-x + t) / 2, y2 = (-x - t) / 2;
        if (lons_mod3(y1) == 1) cnt++;
        if (t != 0 && lons_mod3(y2) == 1) cnt++;
    }
    return cnt;
}

static long long lons_layer(long long m, long long v, long long N) {
    if (v > N) return 0;
    long long rem = N - v;
    if ((m % 2) == 0) {
        if (rem % 24 == 0) return lons_cntB(rem / 24);
    } else {
        if (rem % 8 == 0) return lons_cntA(rem / 8);
    }
    return 0;
}

seq_t a(idx_t n) {
    long long N = (long long)n;
    long long K = lons_isqrt(N) / 4 + 2;
    long long total = 0;
    for (long long m = -K; m <= K; m++) {
        long long t = 4 * m + 3;
        total += lons_layer(m, 16 * m * m, N);
        total += lons_layer(m, t * t, N);
    }
    return (seq_t)total;
}
