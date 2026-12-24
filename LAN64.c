#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main(int argc, char *argv[]) {
	printf("Number of arguments: %d\n", argc);

	for (int i = 0; i < argc; i++) {
		printf("argv[%d]: %s\n", i, argv[i]);
	
	}
	FILE *ptr;
	ptr = fopen(argv[1], "rb");
	unsigned char buffer[2];
	int64_t read;
	int64_t reg[32] = {0};
	int64_t mem[1024] = {0};
	reg[0] = 0;
	reg[15] = -1;
	reg[16] = 0; // instruction pointer
	unsigned char first;
	unsigned char second;
	unsigned char third;
	unsigned char forth;
	int64_t n = 0;
	while(fread(buffer, sizeof(buffer), 1, ptr)){
		

		mem[n] = (buffer[0]<<8) + buffer[1];
		//printf((char *) buffer );
		//first = buffer[0]>>4;
		//printf("%d\n", (int)first);
		//second = buffer[0]-first;
		//printf("%d\n", (int)second);
		n++;
	}
	int halt=0;
	while(1){
		read = mem[reg[16]];
		//first = (unsigned char)(read>>12);
		//second = (unsigned char)((read>>8) - (first<<4));
		//third = (unsigned char)((read>>4) - (first<<8) - (second<<4));
		//forth = (unsigned char)(read - (first<<12) - (second<<8) - (third<<4));
		

		first = (unsigned char)(read>>12) & 0xF;
		second = (unsigned char)(read>>8) & 0xF;// - (first<<4));
		third = (unsigned char)(read>>4) & 0xF;// - (first<<8) - (second<<4));
		forth = (unsigned char)read & 0xF;// - (first<<12) - (second<<8) - (third<<4));
		printf("%d, %d, %d, %d\n", first, second, third, forth);
		switch(first){
			case 0:
				break;
			case 1:
				switch(second>>1){
					case 0: // add
						if(second & 0x1){
							reg[forth] = reg[forth] + (int64_t)third;
						} else {
							reg[forth] = reg[forth] + reg[third];
						}
						printf("add");
						break;

					case 1: // sub
						if(second & 0x1){
							reg[forth] = reg[forth] - (int64_t)third;
						} else {
							reg[forth] = reg[forth] - reg[third];
						}
						break;

					case 2: // mul
						if(second & 0x1){
							reg[forth] = reg[forth] * (int64_t)third;
						} else {
							reg[forth] = reg[forth] * reg[third];
						}
						break;

					case 3: // div
						if(second & 0x1){
							reg[forth] = reg[forth] / (int64_t)third;
						} else {
							reg[forth] = reg[forth] / reg[third];
						}
						break;
				}
				break;
			case 4:
				reg[second] = ((int64_t)(third)<<4) + (int64_t)forth;
				printf("const");
				break;
			case 0b0101:
				if(second == 0b0101){
					halt = 1;
				}
				break;
		}
		reg[16]++;
		for(int i = 0; i<16; i++){
			printf("%ld, ", reg[i]);
		}
		printf("    :%ld rip\n", reg[16]);
		if(halt){
			break;
		}
	}

 

	

	return 0;
}
