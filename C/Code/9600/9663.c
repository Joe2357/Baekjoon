#include <stdio.h>

typedef char bool;
const bool true = 1;
const bool false = 0;

#define MAX_IDX 15

int placed[MAX_IDX + 1];

int backtrack(int row, int n) {
	if (row == n) {
		return 1;
	}

	int count = 0;
	for (int i = 0; i < n; ++i) {
		bool is_safe = true;
		for (int j = 0; j < row; j++) {
			if (placed[j] == i || placed[j] - j == i - row || placed[j] + j == i + row) {
				is_safe = false;
				break;
			}
		}
		if (is_safe) {
			placed[row] = i;
			count += backtrack(row + 1, n);
			placed[row] = 0;
		}
	}
	return count;
}

int main() {
	int n;
	scanf("%d", &n);
	printf("%d", backtrack(0, n));
	return 0;
}