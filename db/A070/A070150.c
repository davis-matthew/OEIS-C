/*
 * A070150  Triangular areas of integer Heronian triangles.
 * https://oeis.org/A070150
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, nice
 * Formula:   search. Go through the integer triangles [A070080(k),
 *            A070081(k), A070082(k)] in order of perimeter, then smallest
 *            side. Keep those whose area is a whole number (Heron's formula)
 *            and is also a triangular number (8*area+1 is a square). a(n) =
 *            A070086(A070148(n)) is the area of the n-th triangle kept
 * Range:     u8 n <= 10, u16 n <= 43, u32 n <= 43, u64 n <= 43, u128 n <= 43,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 43 (2026-11-21)
 * Helpers:   isqrt_u128_to_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128_to_u64.h"

seq_t a(idx_t n)
{
    idx_t count = 0;
    for (idx_t p = 6; ; p += 2) {          /* Heronian triangles have even perimeter */
        idx_t max_x = p / 3;
        for (idx_t x = 1; x <= max_x; ++x) {
            idx_t max_y = (p - x) / 2;
            for (idx_t y = x; y <= max_y; ++y) {
                idx_t z = p - x - y;
                if (x + y <= z) continue;
                /* 16*area^2 = p*(p-2x)*(p-2y)*(p-2z) */
                unsigned __int128 N =
                    (unsigned __int128)p *
                    (unsigned __int128)(p - 2 * x) *
                    (unsigned __int128)(p - 2 * y) *
                    (unsigned __int128)(p - 2 * z);
                unsigned long long r = isqrt_u128_to_u64(N);
                if ((unsigned __int128)r * r != N) continue;
                if (r % 4ULL != 0) continue;
                unsigned long long area = r / 4ULL;
                if (area == 0) continue;
                /* area is triangular iff 8*area+1 is a perfect square */
                unsigned __int128 t = (unsigned __int128)area * 8u + 1u;
                unsigned long long s = isqrt_u128_to_u64(t);
                if ((unsigned __int128)s * s != t) continue;
                ++count;
                if (count == n) return (seq_t)area;
            }
        }
    }
}
