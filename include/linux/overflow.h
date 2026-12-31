#ifndef _LINUX_OVERFLOW_H
#define _LINUX_OVERFLOW_H
#include <linux/kernel.h>
#define check_add_overflow(a,b,d) ({ typeof(a) _a=(a); typeof(b) _b=(b); *(d)=_a+_b; _b > (typeof(b))(-1) - _a; })
#define check_sub_overflow(a,b,d) ({ typeof(a) _a=(a); typeof(b) _b=(b); *(d)=_a-_b; _b > _a; })
#define check_mul_overflow(a,b,d) ({ typeof(a) _a=(a); typeof(b) _b=(b); *(d)=_a*_b; _a && _b > (typeof(b))(-1)/_a; })
#define size_add(a,b) ((a)+(b))
#define size_sub(a,b) ((a)-(b))
#define size_mul(a,b) ((a)*(b))
#define array_size(a,b) ((a)*(b))
#define array3_size(a,b,c) ((a)*(b)*(c))
#define struct_size(p,m,n) (sizeof(*(p)) + (n)*sizeof(*(p)->m))
#endif
