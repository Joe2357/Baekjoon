#include <stdio.h>

typedef char bool;
const bool true = 1;
const bool false = 0;

#define MAX_IDX 1000

int circular_queue[MAX_IDX + 1];
int front = 0, rear = 0;
int size = 0;

bool is_empty() {
	return size == 0;
}

void enqueue(int value) {
	circular_queue[rear] = value;
	rear = (rear + 1) % (MAX_IDX + 1);
	size++;
	return;
}

int dequeue() {
	if (is_empty()) {
		return -1;
	}
	int value = circular_queue[front];
	front = (front + 1) % (MAX_IDX + 1);
	size--;
	return value;
}

int main() {
	int n;
	scanf("%d", &n);
	for (int i = 1; i <= n; ++i) {
		enqueue(i);
	}

	while (size > 1) {
		printf("%d ", dequeue());
		enqueue(dequeue());
	}
	printf("%d", dequeue());

	return 0;
}