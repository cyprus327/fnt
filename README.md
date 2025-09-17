# fnt

A simple single header fixed point implementation

## Capabilities

- Either 32 or 64 bits (64 only on compilers supporting `__int128_t`)
- Math functions (sqrt, sin, cos, tan, mod)
- Variable whole / fractional bits

## Functions and Macros

```c
#define FNT_BITS  // 32 or 64
#define FNT_WBITS // anything <= FNT_BITS

#define FNT_FBITS // FNT_BITS - FNT_WBITS
#define FNT_FMASK // bitmask for fractional part

// if you want to use the slower but more accurate trig (sin) functions
#define FNT_SLOW_TRIG

// only when FNT_SLOW_TRIG defined and FNT_TRIG_TERMS not already defined
#define FNT_TRIG_TERMS 16 // the default terms for computing sin

// properly convert a constant to fixed point
#define FNT_ROUND_CONST(x)

// get the fractional part of x
#define FNT_FRACPART(x)

// conversions
#define FNT_FROM_INT(x) // return fnt   from an int
#define FNT_TO_INT(x)   // return int   from a  fnt
#define FNT_TO_FLOAT(x) // return float from a  fnt

#define FNT_ADD(x, y) // x + y
#define FNT_SUB(x, y) // x - y
#define FNT_MUL(x, y) // x * y
#define FNT_DIV(x, y) // x / y
#define FNT_ABS(x)    // abs(x)

#define FNT_MINVAL // smallest representable value with the defined bits 
#define FNT_MAXVAL // largest representable value with the defined bits

// constants
#define FNT_ONE	     // 1
#define FNT_ONE_HALF // 0.5
#define FNT_TWO	     // 2
#define FNT_THREE    // 3
#define FNT_PI       // PI
#define FNT_TWO_PI   // PI * 2
#define FNT_HALF_PI  // PI / 2 
#define FNT_INV_PI   // 1.0 / PI
#define FNT_E        // 2.718...

// functions
FNT_FUNC fnt fnt_add(fnt x, fnt y); // x + y
FNT_FUNC fnt fnt_sub(fnt x, fnt y); // x - y
FNT_FUNC fnt fnt_mul(fnt x, fnt y); // x * y
FNT_FUNC fnt fnt_div(fnt x, fnt y); // x / y
FNT_FUNC fnt fnt_mod(fnt x, fnt y); // x % y
FNT_FUNC fnt fnt_sqrt(fnt x);       // sqrt(x)
FNT_FUNC fnt fnt_sin(fnt x);        // sin(x)
FNT_FUNC fnt fnt_cos(fnt x);        // cos(x)
FNT_FUNC fnt fnt_tan(fnt x);        // tan(x)
```
