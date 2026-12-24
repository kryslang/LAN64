#include <stdio.h>
#include <stdlib.h>


int main(int argc, char *argv[]) {
	printf("Number of arguments: %d\n", argc);

	for (int i = 0; i < argc; i++) {
		printf("argv[%d]: %s\n", i, argv[i]);
	

	FILE *ptr;
	ptr = fopen(argv[1], "wb");
	unsigned char buffer[] = {0x41, 0x10, 0x11, 0x41, 0x45, 0x02, 0x12, 0x51, 0b01010101, 0b10101010};
	fwrite(buffer, sizeof(buffer), 1, ptr);
	//printf((char *)buffer);


	}

	return 0;
}


