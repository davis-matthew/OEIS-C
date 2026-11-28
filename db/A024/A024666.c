/*
 * A024666  Positions of odd numbers in A003325.
 * https://oeis.org/A024666
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th odd term of A003325 (sums of 2
 *            positive cubes); computed by scanning A003325
 * Range:     u8 n <= 67, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 67 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static int a3325_cmp(const void *p, const void *q) {
	uint64_t x = *(const uint64_t *)p, y = *(const uint64_t *)q;
	return (x > y) - (x < y);
}

static uint64_t *a3325_tab = NULL;
static idx_t a3325_cnt = 0;

static void a3325_build(uint64_t X) {
	uint64_t B = 1, i, j, cap = 0, cnt = 0;
	uint64_t *v;
	while ((B + 1) * (B + 1) * (B + 1) < X) B++;
	for (i = 1; i <= B; i++) {
		uint64_t i3 = i * i * i;
		if (2 * i3 > X) break;
		for (j = i; j <= B; j++) {
			if (i3 + j * j * j > X) break;
			cap++;
		}
	}
	v = (uint64_t *)malloc((cap + 1) * sizeof(uint64_t));
	for (i = 1; i <= B; i++) {
		uint64_t i3 = i * i * i;
		if (2 * i3 > X) break;
		for (j = i; j <= B; j++) {
			uint64_t s = i3 + j * j * j;
			if (s > X) break;
			v[cnt++] = s;
		}
	}
	qsort(v, (size_t)cnt, sizeof(uint64_t), a3325_cmp);
	{
		uint64_t u = 0;
		for (i = 0; i < cnt; i++)
			if (u == 0 || v[i] != v[u - 1]) v[u++] = v[i];
		cnt = u;
	}
	free(a3325_tab);
	a3325_tab = v;
	a3325_cnt = (idx_t)cnt;
}

static seq_t A003325_a(idx_t n) {
	if (n == 0) return 0;
	if (n > a3325_cnt) {
		uint64_t X = 1024;
		while (X < (uint64_t)n * 16) X *= 2;
		for (;;) {
			a3325_build(X);
			if (a3325_cnt >= n) break;
			X *= 4;
		}
	}
	return (seq_t)a3325_tab[n - 1];
}

seq_t a(idx_t n) {
	idx_t i = 0, found = 0;
	if (n == 0) return 0;
	while (found < n) {
		i++;
		if ((A003325_a(i) & 1) == 1) found++;
	}
	return (seq_t)i;
}
