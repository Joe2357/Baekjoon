#include <stdio.h>

typedef char bool;
const bool true = 1;
const bool false = 0;

#define MAX_IDX 50

int building[MAX_IDX];
int n;

#define max(a, b) ((a) > (b) ? (a) : (b))

void read_input() {
	scanf("%d", &n);
	for (int i = 0; i < n; ++i) {
		scanf("%d", &building[i]);
	}
	return;
}

int solve() {
	int ans = 0;

	for (int i = 0; i < n; ++i) {
		int temp = 0;

		// 왼쪽 건물 검사
		for (int j = 0; j < i; ++j) {
			bool visible = true;

			for (int k = j + 1; k < i; ++k) {
				if ((long long)(building[k] - building[i]) * (j - i) <= (long long)(building[j] - building[i]) * (k - i)) {
					visible = false;
					break;
				}
			}

			temp += visible;
		}

		// 오른쪽 건물 검사
		for (int j = i + 1; j < n; ++j) {
			bool visible = true;

			for (int k = i + 1; k < j; ++k) {
				if ((long long)(building[k] - building[i]) * (j - i) >= (long long)(building[j] - building[i]) * (k - i)) {
					visible = false;
					break;
				}
			}

			temp += visible;
		}

		ans = max(ans, temp);
	}

	return ans;
}

int main() {
	read_input();
	printf("%d", solve());
	return 0;
}