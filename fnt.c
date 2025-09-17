#ifndef FNT_H
#define FNT_H

#include <stdint.h>

#ifndef FNT_FUNC
    #define FNT_FUNC static
#endif

#ifndef FNT_BITS
    #define FNT_BITS 64
#endif

#if 32 == FNT_BITS
    typedef int32_t  fnt;
    typedef int64_t	fntd;
    typedef uint32_t fntu;
    typedef uint64_t fntud;
#elif 64 == FNT_BITS
    typedef int64_t     fnt;
    typedef __int128_t  fntd;
    typedef uint64_t    fntu;
    typedef __uint128_t fntud;
#else
    #error "FNT_BITS must be to 32 or 64"
#endif

#ifndef FNT_WBITS
    #if 32 == FNT_BITS
        #define FNT_WBITS 16
    #else
        #define FNT_WBITS 32
    #endif
#endif

#if !defined(FNT_TRIG_TERMS) && defined(FNT_SLOW_TRIG)
    #define FNT_TRIG_TERMS 16
#endif

#if FNT_WBITS > FNT_BITS
    #error "FNT_WBITS must be <= FNT_BITS"
#endif

#define FNT_FBITS (FNT_BITS - FNT_WBITS)
#define FNT_FMASK (((fnt)1 << FNT_FBITS) - 1)

#define FNT_ROUND_CONST(x) ((fnt)((x) * FNT_ONE + ((x) >= 0 ? 0.5 : -0.5)))
#define FNT_FRACPART(x) ((fnt)(x) & FNT_FMASK)

#define FNT_FROM_INT(x) ((fntd)(x) << FNT_FBITS)
#define FNT_TO_INT(x)   ((x) >> FNT_FBITS)

#define FNR_FROM_FLOAT(x) ((fnt)(x) * FNT_ONE)
#define FNT_TO_FLOAT(x)   ((float)((x) * (1.f / (float)(1ll << FNT_FBITS))))

#define FNT_ADD(x, y) ((fnt)((x) + (y)))
#define FNT_SUB(x, y) ((fnt)((x) - (y)))
#define FNT_MUL(x, y) ((fnt)(((fntd)(x) * (fntd)(y)) >> FNT_FBITS))
#define FNT_DIV(x, y) ((fnt)(((fntd)(x) << FNT_FBITS) / (fntd)(y)))

#define FNT_MINVAL ((fnt)((fnt)(-((fntd)1 << (FNT_BITS - 1)) / (1ll << FNT_FBITS))))
#define FNT_MAXVAL ((fnt)((fnt)(((fntd)1 << (FNT_BITS - 1)) - 1) / (1ll << FNT_FBITS)))

#define FNT_ONE	     ((fnt)((fnt)1 << FNT_FBITS))
#define FNT_ONE_HALF (FNT_ONE >> 1)
#define FNT_TWO	     (FNT_ONE + FNT_ONE)
#define FNT_THREE    (FNT_TWO + FNT_ONE)
#define FNT_PI       FNT_ROUND_CONST(1.0 * 3.141592653589793238462643383279502884)
#define FNT_TWO_PI   FNT_ROUND_CONST(2.0 * 3.141592653589793238462643383279502884)
#define FNT_HALF_PI  FNT_ROUND_CONST(0.5 * 3.141592653589793238462643383279502884)
#define FNT_INV_PI   FNT_ROUND_CONST(1.0 / 3.141592653589793238462643383279502884)
#define FNT_E	     FNT_ROUND_CONST(2.7182818284590452354)

#define FNT_ABS(x) ((x) < 0 ? -(x) : (x))

FNT_FUNC fnt fnt_add(fnt x, fnt y);
FNT_FUNC fnt fnt_sub(fnt x, fnt y);
FNT_FUNC fnt fnt_mul(fnt x, fnt y);
FNT_FUNC fnt fnt_div(fnt x, fnt y);
FNT_FUNC fnt fnt_mod(fnt x, fnt y);
FNT_FUNC fnt fnt_sqrt(fnt x);
FNT_FUNC fnt fnt_sin(fnt x);
FNT_FUNC fnt fnt_cos(fnt x);
FNT_FUNC fnt fnt_tan(fnt x);

#ifdef FNT_IMPL

FNT_FUNC fnt fnt_add(fnt x, fnt y) {
    return x + y;
}

FNT_FUNC fnt fnt_sub(fnt x, fnt y) {
    return x - y;
}

FNT_FUNC fnt fnt_mul(fnt x, fnt y) {
	return ((fntd)x * (fntd)y) >> FNT_FBITS;
}

FNT_FUNC fnt fnt_div(fnt x, fnt y) {
	return (0 == y) ? 0 : (((fntd)x << FNT_FBITS) / (fntd)y);
}

FNT_FUNC fnt fnt_mod(fnt x, fnt y) {
    return !y ? 0 : x % y;
}

FNT_FUNC fnt fnt_sqrt(fnt x) {
    if (x < 0) {
        return -1;
    }
    if (0 == x || FNT_ONE == x) {
        return x;
    }

    char invert = 0;
    if (x < FNT_ONE && x > 0) {
        invert = 1;
        x = FNT_DIV(FNT_ONE, x);
    }

    int iter = FNT_FBITS;
    if (x > FNT_ONE) {
        fnt s = x;
        iter = 0;
        while (s > 0) {
            s >>= 2;
            iter += 1;
        }
    }

    fnt l = (x >> 1) + 1;
    for (int i = 0; i < iter; i += 1) {
        l = (l + fnt_div(x, l)) >> 1;
    }

    return invert ? FNT_DIV(FNT_ONE, l) : l;
}

#ifdef FNT_SLOW_TRIG

FNT_FUNC fnt fnt_sin(fnt x) {
    x = fnt_mod(x, FNT_TWO_PI);

	fnt v = FNT_ONE;

	const fnt xx = FNT_MUL(x, x);

	for (int k = FNT_TRIG_TERMS - 1; k >= 0; k -= 1) {
        // v = 1 - x * x / (2 * k + 2) / (2 * k + 3) * v

		const fnt kf = FNT_FROM_INT(k);
		
		const fnt km = FNT_MUL(kf, FNT_TWO);

		const fnt k2 = FNT_ADD(km, FNT_TWO);
		const fnt k3 = FNT_ADD(km, FNT_THREE);

		const fnt a = FNT_DIV(xx, k2);
		const fnt b = FNT_DIV(a, k3);
		const fnt c = FNT_MUL(b, v);

		v = FNT_SUB(FNT_ONE, c);
	}

	return FNT_MUL(x, v);
}

#else

FNT_FUNC fnt fnt_sin(fnt x) {
    x = fnt_mod(x, FNT_TWO_PI);

    char neg = 0;
    if (x > FNT_PI) {
        x -= FNT_PI;
        neg = 1;
    }
    if (x > FNT_HALF_PI) {
        x = FNT_PI - x;
    }

    const fnt C1 = FNT_ROUND_CONST(1.0);
    const fnt C2 = FNT_ROUND_CONST(-0.1666666664);
    const fnt C3 = FNT_ROUND_CONST(0.0083333315);
    const fnt C4 = FNT_ROUND_CONST(-0.0001984090);

    const fnt x2 = FNT_MUL(x, x);
    
    fnt res = FNT_MUL(x2, C4);
        res = FNT_ADD(res, C3);
        res = FNT_MUL(res, x2);
        res = FNT_ADD(res, C2);
        res = FNT_MUL(res, x2);
        res = FNT_ADD(res, C1);
        res = FNT_MUL(res, x);

    return neg ? -res : res;
}

#endif // FNT_SLOW_TRIG

FNT_FUNC fnt fnt_cos(fnt x) {
    return fnt_sin(FNT_ADD(x, FNT_HALF_PI));
}

FNT_FUNC fnt fnt_tan(fnt x) {
    return fnt_div(fnt_sin(x), fnt_cos(x));
}

#endif // FNT_IMPL

#endif // FNT_H
