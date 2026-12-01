/* pointlight */
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include <stdio.h>
#include <math.h>
static int failures=0;
static void check(const char*n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

/* point light shadows need a cube face index from the direction */
static int face_of(double x, double y, double z) {
    double ax = fabs(x), ay = fabs(y), az = fabs(z);
    if (ax >= ay && ax >= az) return x > 0 ? 0 : 1;
    if (ay >= az) return y > 0 ? 2 : 3;
    return z > 0 ? 4 : 5;
}
/* a cube has 90 degree faces; the seam is where two faces meet */
static int near_seam(double x, double y, double z, double eps) {
    double ax=fabs(x), ay=fabs(y), az=fabs(z);
    double m = ax; if (ay > m) m = ay; if (az > m) m = az;
    if (ax >= m*(1.0-eps) && ay >= m*(1.0-eps)) return 1;
    if (ay >= m*(1.0-eps) && az >= m*(1.0-eps)) return 1;
    if (ax >= m*(1.0-eps) && az >= m*(1.0-eps)) return 1;
    return 0;
}
int main(void) {
    check("px", face_of(1,0,0) == 0);
    check("nx", face_of(-1,0,0) == 1);
    check("py", face_of(0,1,0) == 2);
    check("nz", face_of(0,0,-1) == 5);
    check("seam", near_seam(1,1,0, 0.1) == 1);
    check("not_seam", near_seam(1,0,0, 0.1) == 0);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}
