#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
	printf("Number of arguments: %d\n", argc);

	for (int i = 0; i < argc; i++) {
		printf("argv[%d]: %s\n", i, argv[i]);
	

	FILE *ptr;
	ptr = fopen(argv[1], "rb");
	unsigned char buffer[10];
	fread(buffer, sizeof(buffer), 1, ptr);
	printf((char *)buffer);


	}

	return 0;
}
