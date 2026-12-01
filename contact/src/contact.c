/* contact */
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include <stdio.h>
#include <math.h>
static int failures=0;
static void check(const char*n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

/* contact hardening: penumbra width from blocker distance */
static double penumbra(double light_size, double blocker, double receiver) {
    if (light_size <= 0.0 || receiver <= blocker) return -1.0;
    return light_size * (receiver - blocker) / blocker;
}
/* a wider penumbra needs more taps, but only up to a point */
static int taps(double penumbra_px, double max_px) {
    if (penumbra_px < 0.0 || max_px <= 0.0) return -1;
    if (penumbra_px >= max_px) return 16;
    int n = (int)(penumbra_px * 2.0);
    return n < 1 ? 1 : n;
}
int main(void) {
    check("far_receiver", penumbra(0.1, 1.0, 3.0) > 0.0);
    check("bigger_with_distance", penumbra(0.1, 1.0, 5.0) > penumbra(0.1, 1.0, 3.0));
    check("contact_sharp", penumbra(0.1, 1.0, 1.0001) < 0.01);
    check("bad", penumbra(0.1, 1.0, 1.0) < 0.0);
    check("taps", taps(2.0, 16.0) > 1);
    check("capped", taps(100.0, 16.0) == 16);
    check("t_bad", taps(1.0, 0.0) == -1);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}
