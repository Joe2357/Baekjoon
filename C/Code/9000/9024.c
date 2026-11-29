#include <stdio.h>

const int INF = (int)(2e9 + 1);
#define MAX_IDX (int)(1e6)

int arr[MAX_IDX];
int n, k;

int current_value;
int current_count;

int asc(const void* a, const void* b) {
	if (*(int*)a > *(int*)b) {
		return 1;
	} else if (*(int*)a < *(int*)b) {
		return -1;
	} else {
		return 0;
	}
}

#define abs(x) ((x) < 0 ? -(x) : (x))

void init() {
	current_value = INF;
	current_count = 0;
	return;
}

void read_input() {
	scanf("%d %d", &n, &k);
	for (int i = 0; i < n; ++i) {
		scanf("%d", &arr[i]);
	}
	return;
}

int main() {
	int t;
	scanf("%d", &t);
	while (t--) {
		init();
		read_input();
		qsort(arr, n, sizeof(int), asc);

		for (int i = 0, current_idx = n - 1; i < current_idx;) {
			int diff = k - (arr[i] + arr[current_idx]);
			int abs_diff = abs(diff);

			// 정답의 초기화 부분
			if (abs_diff < current_value) {
				current_value = abs_diff;
				current_count = 0;
			}

			// 정답의 횟수 추가 부분
			if (abs_diff == current_value) {
				if (arr[i] == arr[current_idx]) { // arr[i]와 arr[current_idx]가 같은 값일 경우
					int count = current_idx - i + 1;
					current_count += (count * (count - 1) / 2);
					break;
				} else {
					int left_count = 1;
					int right_count = 1;

					// arr[i]와 arr[current_idx]가 다른 값일 경우
					while (i + 1 < current_idx && arr[i] == arr[i + 1]) {
						i += 1;
						left_count += 1;
					}
					while (current_idx - 1 > i && arr[current_idx] == arr[current_idx - 1]) {
						current_idx -= 1;
						right_count += 1;
					}
					current_count += (left_count * right_count);
				}
			}

			// for 증감식 부분
			if (diff > 0) {
				i += 1;
			} else if (diff < 0) {
				current_idx -= 1;
			} else {
				i += 1;
				current_idx -= 1;
			}
		}

		printf("%d\n", current_count);
	}

	return 0;
}