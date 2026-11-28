/*
 * A060168  Number of orbits of length n under the map whose periodic points
 *          are counted by A001643.
 * https://oeis.org/A060168
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = (1/n)*Sum_{d|n} mu(d)*A001643(n/d), with A001643(n) =
 *            A001643(n-1)+A001643(n-2)+A001643(n-4)+A001643(n-5)+A001643(n-6),
 *            initial values 1,3,4,11,21,42
 * Range:     u8 n <= 9, u16 n <= 18, u32 n <= 36, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 41 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A001643_a(idx_t n) {
	seq_t v0 = 1, v1 = 3, v2 = 4, v3 = 11, v4 = 21, v5 = 42;
	idx_t i;
	if (n <= 1) return v0;
	if (n == 2) return v1;
	if (n == 3) return v2;
	if (n == 4) return v3;
	if (n == 5) return v4;
	if (n == 6) return v5;
	for (i = 7; i <= n; i++) {
		seq_t nx = v5 + v4 + v2 + v1 + v0;
		v0 = v1;
		v1 = v2;
		v2 = v3;
		v3 = v4;
		v4 = v5;
		v5 = nx;
	}
	return v5;
}

static int A060168_mu(idx_t m) {
	int r = 1;
	idx_t p;
	for (p = 2; p * p <= m; p++) {
		if (m % p == 0) {
			m /= p;
			if (m % p == 0) return 0;
			r = -r;
		}
	}
	if (m > 1) r = -r;
	return r;
}

seq_t a(idx_t n) {
	seq_t s = 0;
	idx_t d;
	for (d = 1; d <= n; d++) {
		int mu;
		if (n % d != 0) continue;
		mu = A060168_mu(d);
		if (mu == 0) continue;
		if (mu > 0) s += A001643_a(n / d);
		else s -= A001643_a(n / d);
	}
	return s / n;
}
