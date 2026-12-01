/* bias */
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include <stdio.h>
#include <math.h>
static int failures=0;
static void check(const char*n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

/* depth bias must grow with the slope; too much detaches the shadow */
static double slope_bias(double base, double cos_angle, double max_scale) {
    if (base <= 0.0 || cos_angle <= 0.0) return -1.0;
    double s = 1.0 / cos_angle;
    if (s > max_scale) s = max_scale;
    return base * s;
}
static int peter_pan(double offset_world, double thresh) {
    if (thresh <= 0.0) return -1;
    return offset_world > thresh ? 1 : 0;
}
int main(void) {
    check("flat", fabs(slope_bias(0.01, 1.0, 10.0) - 0.01) < 1e-9);
    check("slope", slope_bias(0.01, 0.5, 10.0) > 0.01);
    check("capped", fabs(slope_bias(0.01, 0.001, 10.0) - 0.1) < 1e-9);
    check("bad", slope_bias(0.0, 1.0, 10.0) < 0.0);
    check("detach", peter_pan(0.5, 0.1) == 1);
    check("ok", peter_pan(0.01, 0.1) == 0);
    check("pp_bad", peter_pan(0.1, 0.0) == -1);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}
