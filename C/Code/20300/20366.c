#include <stdio.h>

#define MAX_IDX 600
const int INF = (int)(2e9 + 1);

int arr[MAX_IDX];
int n;

void read_input() {
	scanf("%d", &n);
	for (int i = 0; i < n; ++i) {
		scanf("%d", &arr[i]);
	}
	return;
}

int asc(const void* a, const void* b) {
	if (*(int*)a > *(int*)b) {
		return 1;
	} else if (*(int*)a < *(int*)b) {
		return -1;
	} else {
		return 0;
	}
}

#define min(a, b) ((a) < (b) ? (a) : (b))
#define abs(x) ((x) < 0 ? -(x) : (x))

// 배열이 겹치지 않는 (a,b)와 (c,d) 쌍을 찾는 문제
// 찾은 쌍으로 (a + d - b - c)의 절댓값이 최소가 되도록 하는 문제
int solve() {
	int ans = INF;

	for (int j = 1; j < n - 2; ++j) {
		for (int k = j + 1; k < n - 1; ++k) {
			int i = 0, l = n - 1;

			while (i < j && l > k) {
				int diff = arr[i] + arr[l] - arr[j] - arr[k];
				ans = min(ans, abs(diff));

				if (diff < 0) {
					++i;
				} else {
					--l;
				}
			}
		}
	}

	return ans;
}

int main() {
	read_input();
	qsort(arr, n, sizeof(int), asc);
	printf("%d", solve());
	return 0;
}