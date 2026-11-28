/*
 * A286549  Restricted growth sequence of A286548 (A003188(n) - n).
 * https://oeis.org/A286549
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence of b(k) = A003188(k) - k,
 *            where A003188(k) = k XOR floor(k/2): a(n) = 1 + number of
 *            distinct values among b(0..n-1) in order of first appearance, or
 *            the index class of b(n)
 * Range:     u8 n <= 466, u16 n <= 65535, u32 n <= 65535, u64 n <= 65535,
 *            u128 n <= 65535, big any n
 * Validated: full, pass, 65536 terms through n = 65535 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
	uint64_t N = (uint64_t)n;
	size_t size = (size_t)(2 * N + 1);
	unsigned int *tab = (unsigned int *)calloc(size, sizeof(unsigned int));
	unsigned int cnt = 0, res = 0;
	uint64_t k;
	if (!tab) return (seq_t)0;
	for (k = 0; k <= N; k++) {
		uint64_t g = k ^ (k >> 1);
		int64_t b = (int64_t)g - (int64_t)k;
		uint64_t v = (uint64_t)(b + (int64_t)N);
		if (tab[v] == 0) tab[v] = ++cnt;
		res = tab[v];
	}
	free(tab);
	return (seq_t)res;
}
