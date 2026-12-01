/* vssm */
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include <stdio.h>
#include <math.h>
static int failures=0;
static void check(const char*n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

/* variance shadow maps: moments and Chebyshev bound */
static double chebyshev(double mean, double var, double d) {
    if (d <= mean) return 1.0;          /* closer than any stored blocker */
    if (var <= 1e-12) return 0.0;
    double p = var / (var + (d - mean) * (d - mean));
    return p > 1.0 ? 1.0 : p;
}
/* light bleeding happens when the bound is too loose near an occluder */
static int light_bleed(double mean, double var) {
    if (var < 0.0) return -1;
    return var > 0.25 ? 1 : 0;
}
int main(void) {
    check("fully_lit", chebyshev(0.5, 0.01, 0.4) == 1.0);   /* closer than the stored depth */
    check("shadowed", chebyshev(0.5, 0.01, 0.9) < 0.5);
    check("zero_var", chebyshev(0.5, 0.0, 0.9) == 0.0);
    check("bleed", light_bleed(0.5, 0.5) == 1);
    check("no_bleed", light_bleed(0.5, 0.01) == 0);
    check("bl_bad", light_bleed(0.5, -1.0) == -1);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}
