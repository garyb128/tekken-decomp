#ifndef GTE_H
#define GTE_H
/* PS1 geometry coprocessor (COP2) from C. Data registers: 0-5 = V0..V2 (xy, z), 12-14 = SXY0..2, 16-19 = SZ0..3. */
#define gte_lwc2(r, off, p) __asm__ volatile("lwc2 $" #r "," #off "(%0)" : : "r"(p))
#define gte_swc2(r, off, p) __asm__ volatile("swc2 $" #r "," #off "(%0)" : : "r"(p) : "memory")
#define gte_mfc2(r, x) __asm__ volatile("mfc2 %0,$" #r : "=r"(x))
#define gte_otz(x) __asm__ volatile("mfc2 %0,$19\n\tnop\n\tsra %0,%0,2" : "=r"(x)) /* depth / 4, for the ordering table */
#define gte_mtc2(r, x) __asm__ volatile("mtc2 %0,$" #r : : "r"(x))
#define gte_nop() __asm__ volatile("nop")
#define gte_rtps() __asm__ volatile("cop2 0x0180001") /* transform one point */
#define gte_nclip() __asm__ volatile("cop2 0x1400006") /* which way three screen points turn */
#define gte_gpf() __asm__ volatile("cop2 0x198003D") /* IR1..3 * IR0 >> 12 */
#define gte_rtpt() __asm__ volatile("cop2 0x0280030") /* transform three points */

#define gte_ldv0(p) { gte_lwc2(0, 0, p); gte_lwc2(1, 4, p); }
#define gte_ldv3(p) { gte_ldv0(p); gte_lwc2(2, 8, p); gte_lwc2(3, 12, p); gte_lwc2(4, 16, p); gte_lwc2(5, 20, p); }
#endif
