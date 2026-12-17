#include <math.h>
#include <stdio.h>

int main(void)
{
    double alpha;
    char line[128], extra;

    printf("Enter alpha in radians: ");
    fflush(stdout);
    if (!fgets(line, sizeof line, stdin) ||
        sscanf(line, "%lf %c", &alpha, &extra) != 1 || !isfinite(alpha)) {
        fprintf(stderr, "Enter a finite number.\n");
        return 1;
    }

    const double s = sin(alpha);
    const double c = cos(alpha);
    const double eps = 1e-12;

    // 1 + sin(2a) = (cos(a) + sin(a))^2. Avoid cancellation near zero.
    if (fabs(c + s) < eps) {
        puts("z1 and z2 are undefined (zero denominators).");
        return 0;
    }

    double z1 = (1 - 2 * s * s) / (1 + sin(2 * alpha));
    if (fabs(c + s) < 1e-4 || !isfinite(z1)) {
        z1 = (c - s) / (c + s);
    }
    printf("z1 = %.10g\n", z1);

    if (fabs(c) < eps) {
        puts("z2 is undefined (tan(alpha) is undefined).");
    } else {
        const double t = tan(alpha);
        const double z2 = (1 - t) / (1 + t);
        printf("z2 = %.10g\n", z2);
    }
    return 0;
}
