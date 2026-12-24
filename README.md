# LAN64

An emulator of the made up architecture LAN64. 

## How it works

It goes through each word (=two bytes) in the specified file and executes those instructions.

### Instructions

it reads 16-bit instructions 4-bits at a time. letters "i" and "p" are logic flags.

In arithmetic operations the bits are cut to fit in 64-bits, if an overflow would happen r31 will be set to 1.
"i" = small constant. (it reads a 4-bit nuber intstead of the first register)
* 0001:
    * 000i: add, reg2=reg2+reg1 ex.: 00010000 0001(+)0010 = add r1 r2 
    * 001i: sub, reg2=reg2-reg1 ex.: 00010010 0001(-)0010 = sub r1 r2
    * 010i: mul, reg2=reg2*reg1 ex.: 00010100 0001(*)0010 = mul r1 r2
    * 011i: div, reg2=reg2/reg1 ex.: 00010110 0001(*)0010 = div r1 r2
* 0010:
* 0011:
* 0100: const, reg1 = val1 ex.: 0100 0001(reg1) 00010000(8-bit constant) = const r1 16
## How to use 

### Dependencies

* It only uses the C standard library.

### Building

```
gcc ase.c -o ase
gcc LAN64.c -o LAN64
```


### Executing program

* there are two parts, the asembler (for now just writes a constant test program) and the emulator
```
./ase pro # writes the program to "pro"

./LAN64 pro # executes the program in "pro"
```
