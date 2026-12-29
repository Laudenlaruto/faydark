/* srs/sceVu0RotMatrix ..: Sony SDK libvu0: the functions that are ordinary C. The others work in VU0 macro instructions: asm. */

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

extern void sceVu0UnitMatrix(sceVu0FMATRIX m);
extern void sceVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2);
extern void sceVu0OuterProduct(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2);
extern void sceVu0Normalize(sceVu0FVECTOR v0, sceVu0FVECTOR v1);
extern void sceVu0TransposeMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1);
extern void sceVu0InversMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1);
extern void sceVu0ScaleVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float t);
extern void sceVu0TransMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR tv);
extern void sceVu0CopyVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1);
extern void sceVu0RotMatrixX(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rx);
extern void sceVu0RotMatrixY(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float ry);
extern void sceVu0RotMatrixZ(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rz);

void sceVu0RotMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR rot)
{
    sceVu0RotMatrixZ(m0, m1, rot[2]);
    sceVu0RotMatrixY(m0, m0, rot[1]);
    sceVu0RotMatrixX(m0, m0, rot[0]);
}

/* the matrix from world to camera: position, direction of view, vertical */
void sceVu0CameraMatrix(sceVu0FMATRIX m, sceVu0FVECTOR p, sceVu0FVECTOR zd, sceVu0FVECTOR yd)
{
    sceVu0FMATRIX t;
    sceVu0FVECTOR xd;

    sceVu0UnitMatrix(t);
    sceVu0OuterProduct(xd, yd, zd);
    sceVu0Normalize(t[0], xd);
    sceVu0Normalize(t[2], zd);
    sceVu0OuterProduct(t[1], t[2], t[0]);
    sceVu0TransMatrix(t, t, p);
    sceVu0InversMatrix(m, t);
}

void sceVu0NormalLightMatrix(sceVu0FMATRIX m, sceVu0FVECTOR l0, sceVu0FVECTOR l1, sceVu0FVECTOR l2)
{
    sceVu0FVECTOR t;

    sceVu0ScaleVector(t, l0, -1.0f);
    sceVu0Normalize(m[0], t);
    sceVu0ScaleVector(t, l1, -1.0f);
    sceVu0Normalize(m[1], t);
    sceVu0ScaleVector(t, l2, -1.0f);
    sceVu0Normalize(m[2], t);
    m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[3][3] = 1.0f;
    sceVu0TransposeMatrix(m, m);
}

void sceVu0LightColorMatrix(sceVu0FMATRIX m, sceVu0FVECTOR c0, sceVu0FVECTOR c1, sceVu0FVECTOR c2, sceVu0FVECTOR a)
{
    sceVu0CopyVector(m[0], c0);
    sceVu0CopyVector(m[1], c1);
    sceVu0CopyVector(m[2], c2);
    sceVu0CopyVector(m[3], a);
}

/* the matrix from camera to screen: distance of the screen, scale, centre, range of z on the screen and in space */
void sceVu0ViewScreenMatrix(sceVu0FMATRIX m, float scrz, float ax, float ay, float cx, float cy, float zmin, float zmax,
                            float nearz, float farz)
{
    sceVu0FMATRIX t;
    float az;
    float cz;

    cz = (-zmax * nearz + zmin * farz) / (-nearz + farz);
    az = farz * nearz * (-zmin + zmax) / (-nearz + farz);
    sceVu0UnitMatrix(m);
    m[0][0] = scrz;
    m[1][1] = scrz;
    m[2][2] = 0.0f;
    m[3][3] = 0.0f;
    m[3][2] = 1.0f;
    m[2][3] = 1.0f;
    sceVu0UnitMatrix(t);
    t[0][0] = ax;
    t[1][1] = ay;
    t[2][2] = az;
    t[3][0] = cx;
    t[3][1] = cy;
    t[3][2] = cz;
    sceVu0MulMatrix(m, t, m);
}

/* flattens onto the plane a * x + b * y + c * z = 1, for a light at a point (mode 1) or from a direction (mode 0) */
void sceVu0DropShadowMatrix(sceVu0FMATRIX m, sceVu0FVECTOR lp, float a, float b, float c, int mode)
{
    if (mode) {
        float x, y, z, d;

        x = lp[0];
        y = lp[1];
        z = lp[2];
        d = 1.0f - (a * x + b * y + c * z);
        m[0][0] = a * x + d;
        m[1][0] = b * x;
        m[2][0] = c * x;
        m[3][0] = -x;
        m[0][1] = a * y;
        m[1][1] = b * y + d;
        m[2][1] = c * y;
        m[3][1] = -y;
        m[0][2] = a * z;
        m[1][2] = b * z;
        m[2][2] = c * z + d;
        m[3][2] = -z;
        m[0][3] = a;
        m[1][3] = b;
        m[2][3] = c;
        m[3][3] = d - 1.0f;
    } else {
        float x, y, z, n, s;

        x = lp[0];
        y = lp[1];
        z = lp[2];
        n = a * x + b * y + c * z;
        s = -1.0f / n;
        m[0][0] = s * (a * x - n);
        m[1][0] = s * (b * x);
        m[2][0] = s * (c * x);
        m[3][0] = s * -x;
        m[0][1] = s * (a * y);
        m[1][1] = s * (b * y - n);
        m[2][1] = s * (c * y);
        m[3][1] = s * -y;
        m[0][2] = s * (a * z);
        m[1][2] = s * (b * z);
        m[2][2] = s * (c * z - n);
        m[3][2] = s * -z;
        m[0][3] = 0.0f;
        m[1][3] = 0.0f;
        m[2][3] = 0.0f;
        m[3][3] = s * -n;
    }
}

void sceVu0CopyVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1)
{
    v0[0] = v1[0];
    v0[1] = v1[1];
    v0[2] = v1[2];
}
