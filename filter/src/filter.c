/* filter */
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include <stdio.h>
#include <math.h>
static int failures=0;
static void check(const char*n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

/* filter: PCF taps and the penumbra they can resolve */
static int taps_for(double radius_px) {
    if (radius_px < 0.0) return -1;
    if (radius_px < 1.0) return 1;
    int n = (int)(radius_px * radius_px);
    return n < 4 ? 4 : n;
}
/* the filter can only resolve penumbrae wider than one texel */
static int resolvable(double penumbra_texels) {
    if (penumbra_texels < 0.0) return -1;
    return penumbra_texels >= 1.0 ? 1 : 0;
}
int main(void) {
    check("one", taps_for(0.5) == 1);
    check("four", taps_for(2.0) == 4);
    check("more", taps_for(4.0) > taps_for(2.0));
    check("bad", taps_for(-1.0) == -1);
    check("res", resolvable(2.0) == 1);
    check("not_res", resolvable(0.5) == 0);
    check("r_bad", resolvable(-1.0) == -1);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}
