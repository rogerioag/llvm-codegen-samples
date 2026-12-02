int main() {
	int a = 5;
	int b = 10;
	int c = 20;
	int d = 0;

	if (a <= b) {
		if (b <= c) {
			d = 1;
		}
		else {
			d = 2;
		}
	}
	else {
		if (b <= c) {
			d = 3;
		}
		else {
			d = 4;
		}
	}

	return 0;
}
