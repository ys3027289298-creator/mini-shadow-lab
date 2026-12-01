/* culling */
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include <stdio.h>
#include <math.h>
static int failures=0;
static void check(const char*n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

/* shadow culling: only casters inside the light frustum matter */
static int in_light_frustum(double x, double half_width, double depth, double max_depth) {
    if (half_width <= 0.0 || max_depth <= 0.0) return -1;
    if (depth < 0.0 || depth > max_depth) return 0;
    double w = half_width * depth / max_depth;
    return (fabs(x) <= w) ? 1 : 0;
}
/* the saved cost is the fraction culled */
static double saving(int total, int culled) {
    if (total <= 0 || culled < 0) return -1.0;
    return (double)culled / total;
}
int main(void) {
    check("inside", in_light_frustum(0.0, 1.0, 5.0, 10.0) == 1);
    check("out", in_light_frustum(2.0, 1.0, 1.0, 10.0) == 0);
    check("behind", in_light_frustum(0.0, 1.0, -1.0, 10.0) == 0);
    check("beyond", in_light_frustum(0.0, 1.0, 20.0, 10.0) == 0);
    check("bad", in_light_frustum(0, 0, 1, 10) == -1);
    check("saving", fabs(saving(100, 40) - 0.4) < 1e-9);
    check("saving_bad", saving(0, 0) < 0.0);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}
