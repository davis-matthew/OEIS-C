/*
 * A328953  Antiharmonic numbers (A020487) that are not arithmetic (A003601).
 * https://oeis.org/A328953
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m with sigma_2(m) == 0 (mod sigma(m)) and sigma(m)
 *            != 0 (mod tau(m)); found by search
 * Range:     u8 n <= 17, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A328953_test(uint64_t m) {
	uint64_t s1 = 1, t = 1;
	unsigned __int128 s2 = 1;
	uint64_t x = m;
	for (uint64_t p = 2; p * p <= x; p++) {
		if (x % p == 0) {
			uint64_t ts = 1, pw = 1;
			unsigned __int128 t2 = 1, pw2 = 1;
			unsigned e = 0;
			while (x % p == 0) {
				x /= p;
				e++;
				pw *= p;
				pw2 *= (unsigned __int128)p * p;
				ts += pw;
				t2 += pw2;
			}
			s1 *= ts;
			s2 *= t2;
			t *= (e + 1);
		}
	}
	if (x > 1) {
		s1 *= (x + 1);
		s2 *= (1 + (unsigned __int128)x * x);
		t *= 2;
	}
	if (s2 % s1 != 0) return 0;
	if (s1 % t == 0) return 0;
	return 1;
}

seq_t a(idx_t n) {
	uint64_t count = 0, j = 1;
	while (count < (uint64_t)n) {
		j++;
		if (A328953_test(j)) count++;
	}
	return (seq_t)j;
}
