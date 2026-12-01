# fib.c

Fibonacci calculator program. Last updated `1 December 2026`.

See the [homepage](https://s0ftwave.net/fib/).

![Screenshot](/fibScreen1.png)

## Usage

To run: `fib <nth Fibonacci number>` (prints the number only)

| Flag | Long form | Effect |
|------|-----------|--------|
| `-s` | `--silent` | Don't print the output number. |
| `-t` | `--time`   | Print calc time. |
| `-d` | `--digits` | Print digit count. |

Params can be mixed and combined. 

## Building

**Build on UNIX** *(requires GMP)*: `gcc fib.c -o fib -lgmp -O3`

**Cross-build for Windows from UNIX** *(requires w64-mingw32 & mingw64-gmp)*: `x86_64-w64-mingw32-gcc fib.c -o fib.exe libgmp-10.dll -O3
`

**Build for MS-DOS** *(requires djgpp and GMP for it)*: `gcc fibdos.c -o fibdos.exe -lgmp -O3 -std=gnu99`


## Credits

Uses [GMP](https://gmplib.org/) for arbitrary precision arithmetic. 


Originally written by [Softwave](https://s0ftwave.net/).
Massive speedups by [Francesco146](https://github.com/Francesco146).
and [LizzyFleckenstein03](https://github.com/LizzyFleckenstein03).

More additions then by myself (Softwave).

## On YouTube

Featured in YouTube videos with together **more than a million views!** 

[![Watch the video](https://img.youtube.com/vi/MbIiAr5dt24/mqdefault.jpg)](https://youtu.be/MbIiAr5dt24)

### [Computers are fast!](https://youtu.be/MbIiAr5dt24)

[![Watch the video](https://img.youtube.com/vi/cmshJmQ6o90/mqdefault.jpg)](https://youtu.be/cmshJmQ6o90)

### [Computers are REALLY fast!](https://youtu.be/cmshJmQ6o90)

## News 

**Coming soon as an iPhone app!** 

## License 

[Public Domain/CC0](https://creativecommons.org/publicdomain/zero/1.0/)

