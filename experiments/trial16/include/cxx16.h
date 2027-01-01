/* A trial C++ wrapper of libc16's and libkitchen16's C headers, included
   before every file. Neither library is changed. */
#define LIBC16_KITCHEN16
#define wchar_t libc16_wchar_t          /* a keyword in C++ */
extern "C" {
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <dos.h>
#include <time.h>
#include <ctype.h>
#include <math.h>
#include <process.h>
}
#undef wchar_t
#undef NULL
#define NULL 0                          /* C++ does not convert void * */

/* What the game uses and libc16 does not have. */
unsigned inp(unsigned port);
#pragma aux inp = "in al,dx" "xor ah,ah" parm [dx] value [ax];
unsigned outp(unsigned port, unsigned value);
#pragma aux outp = "out dx,al" parm [dx] [ax] value [ax];
void _disable(void);
#pragma aux _disable = "cli";
void _enable(void);
#pragma aux _enable = "sti";
inline char *itoa(int n, char *s, int) { sprintf(s, "%d", n); return s; }
