// Rigid-body physics (main/quaternionToMatrix).
#include "body.h"
#include "net.h"

// Rotation matrix of a quaternion (transposed layout, scaled by 2 / |q|^2), products in the textbook order.
void quaternionToMatrixT(Matrix33 *m, Quat *q)
{
    float x = q->x;
    float y = q->y;
    float z = q->z;
    float w = q->w;
    float s = 2.0f / (x * x + y * y + z * z + w * w);
    float xs = x * s;
    float ys = y * s;
    float zs = z * s;
    float wx = w * xs;
    float wy = w * ys;
    float wz = w * zs;
    float xx = x * xs;
    float xy = x * ys;
    float xz = x * zs;
    float yy = y * ys;
    float yz = y * zs;
    float zz = z * zs;
    m->m[0] = 1.0f - (yy + zz);
    m->m[3] = xy + wz;
    m->m[6] = xz - wy;
    m->m[1] = xy - wz;
    m->m[4] = 1.0f - (xx + zz);
    m->m[7] = yz + wx;
    m->m[2] = xz + wy;
    m->m[5] = yz - wx;
    m->m[8] = 1.0f - (xx + yy);
}

// The constant entries of the 4x4 matrix are stored last; written first they change the float numbering.
void quaternionToMatrix(float *m, Quat *q)
{
    float x = q->x;
    float y = q->y;
    float z = q->z;
    float w = q->w;
    float n = x * x + y * y + z * z + w * w;
    float s = 2.0f / n;
    float xs = x * s;
    float ys = y * s;
    float zs = z * s;
    float wx = w * xs;
    float wy = w * ys;
    float wz = w * zs;
    float xx = x * xs;
    float xy = x * ys;
    float xz = x * zs;
    float yy = y * ys;
    float yz = y * zs;
    float zz = z * zs;
    m[0] = 1.0f - (yy + zz);
    m[4] = xy + wz;
    m[8] = xz - wy;
    m[1] = xy - wz;
    m[5] = 1.0f - (xx + zz);
    m[9] = yz + wx;
    m[2] = xz + wy;
    m[6] = yz - wx;
    m[10] = 1.0f - (xx + yy);
    m[15] = 1.0f;
    m[13] = 0;
    m[14] = 0;
    m[3] = 0;
    m[7] = 0;
    m[11] = 0;
    m[12] = 0;
}

// Brings what follows from the turn and the angular momentum up to date: the matrices and the angular speed.
static inline void updateMatrices(_body *b)
{
    quatNormalize(&b->quat);
    quaternionToMatrixT(&b->orient, &b->quat);
    Matrix33 m, t;
    m.m[0] = b->orient.m[0] * b->invInertia[0];
    m.m[3] = b->orient.m[3] * b->invInertia[0];
    m.m[6] = b->orient.m[6] * b->invInertia[0];
    m.m[1] = b->orient.m[1] * b->invInertia[1];
    m.m[4] = b->orient.m[4] * b->invInertia[1];
    m.m[7] = b->orient.m[7] * b->invInertia[1];
    m.m[2] = b->orient.m[2] * b->invInertia[2];
    m.m[5] = b->orient.m[5] * b->invInertia[2];
    m.m[8] = b->orient.m[8] * b->invInertia[2];
    Matrix33 *rot = &b->rot;
    matTranspose(&t, &b->orient);
    matMul(rot, &m, &t);
    matUntransform(&b->angVel, rot, &b->angMom);
}

void bodyUpdateMatrix(_body *b)
{
    updateMatrices(b);
}

static inline void cross(Point3 *dst, const Point3 &a, const Point3 &b)
{
    Point3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    *dst = r;
}

// The velocity of the point `p` of the body: linear velocity plus angular velocity crossed with the offset from the
// center of mass.
void bodyGetVelocity(_body *b, Point3 *p, Point3 *out)
{
    Point3 d;
    d = *p - b->pos;
    cross(out, b->angVel, d);
    *out += b->vel * b->invMass;
}

void bodyGetAcceleration(_body *b, Point3 *p, Point3 *lin, Point3 *ang, Point3 *out)
{
    Point3 r;
    Point3 t;
    Point3 l;
    Point3 c;
    Point3 *pl = &l;
    matUntransform(pl, &b->rot, ang);
    Point3 *pb = &b->pos;
    float rx = p->x - pb->x;
    float ry = p->y - pb->y;
    float rz = p->z - pb->z;
    r.x = rx;
    r.y = ry;
    r.z = rz;
    c.x = l.y * r.z - l.z * r.y;
    c.y = l.z * r.x - pl->x * r.z;
    Point3 *pt = &t;
    c.z = pl->x * r.y - l.y * r.x;
    *out = c;
    pt->x = lin->x * b->invMass;
    t.y = lin->y * b->invMass;
    t.z = lin->z * b->invMass;
    float ox = out->x + pt->x;
    float oy = out->y + t.y;
    float oz = out->z + t.z;
    out->y = oy;
    out->x = ox;
    out->z = oz;
}

// Matched by the permuter farm (8 changed lines from the draft).
void bodyApplyImpulse(_body * b, Point3 p, Point3 n, float e) {
    Point3 r;
    Point3 v;
    float new_var;
    Point3 c1;
    Point3 l;
    Point3 c2;
    Point3 t1;
    Point3 t2;
    Point3 imp;
    float new_var2;
    Point3 c3;
    Point3 t3;
    Point3 * pv = & v;
    bodyGetVelocity(b, & p, pv);
    float vn = pv->x * n . x + v . y * n . y + v . z * n . z;
    float scaled = vn * e;
    float j = scaled - vn;
    if (j <= 0.0f) return;
    Point3 * pb = & b->pos;
    Point3 * pr = & r;
    float invMass = b->invMass;
    pr->x = p . x - pb->x;
    r . y = p . y - pb->y;
    r . z = p . z - pb->z;
    t1 . x = r . y * n . z - r . z * n . y;
    t1 . y = r . z * n . x - pr->x * n . z;
    t1 . z = pr->x * n . y - r . y * n . x;
    c1 = t1;
    Point3 * pl = & l;
    matUntransform(pl, & b->rot, & c1);
    t2 . x = l . y * r . z - l . z * r . y;
    t2 . y = l . z * pr->x - pl->x * r . z;
    t2 . z = pl->x * r . y - l . y * pr->x;
    Point3 * pc2 = & c2;
    * pc2 = t2;
    float k = j / (invMass + (pc2->x * n . x + c2 . y * n . y + c2 . z * n . z));
    Point3 * pvel = & b->vel;
    Point3 * pang = & b->angMom;
    Point3 * pimp = & imp;
    new_var = n . z * k;
    new_var2 = n . y * k;
    pimp->x = n . x * k;
    imp . z = new_var;
    imp . y = new_var2;
    pvel->x += pimp->x;
    pvel->y += imp . y;
    pvel->z += imp . z;
    t3 . x = r . y * imp . z - r . z * imp . y;
    t3 . y = r . z * pimp->x - pr->x * imp . z;
    t3 . z = pr->x * imp . y - r . y * pimp->x;
    Point3 * pc3 = & c3;
    * pc3 = t3;
    pang->x += pc3->x;
    pang->y += c3 . y;
    pang->z += c3 . z;
    matUntransform(& b->angVel, & b->rot, pang);
}

// Box inertia: invInertia[i] = 12 / (mass * k * (sum of the other two squared sides)); w starts random.
void bodyInit(_body *b, float mass, float k, float sx, float sy, float sz)
{
    memset(b, 0, 0x98);
    Quat *q = &b->quat;
    b->quat.z = 1.0f;
    b->invMass = 1.0f / mass;
    b->invInertia[0] = 12.0f / (k * mass * (sy * sy + sz * sz));
    b->invInertia[1] = 12.0f / (k * mass * (sx * sx + sz * sz));
    b->invInertia[2] = 12.0f / (k * mass * (sx * sx + sy * sy));
    eRandState = eRandState * 1664525 + 1013904223;
    b->quat.w = (int)(eRandState >> 16) * (1.0f / 65536.0f);
    quatNormalize(q);
    b->angMom.x = 0;
    b->angMom.y = 0;
    b->angMom.z = 0;
    quatNormalize(q);
    Matrix33 *o = &b->orient;
    float x = q->x;
    float y = q->y;
    float z = q->z;
    float w = q->w;
    float s = 2.0f / (x * x + y * y + z * z + w * w);
    float xs = x * s;
    float ys = y * s;
    float zs = z * s;
    float wx = w * xs;
    float wy = w * ys;
    float wz = w * zs;
    float xx = x * xs;
    float xy = x * ys;
    float xz = x * zs;
    float yy = y * ys;
    float yz = y * zs;
    float zz = z * zs;
    o->m[0] = 1.0f - (yy + zz);
    o->m[3] = xy + wz;
    o->m[6] = xz - wy;
    o->m[1] = xy - wz;
    o->m[4] = 1.0f - (xx + zz);
    o->m[7] = yz + wx;
    o->m[2] = xz + wy;
    o->m[5] = yz - wx;
    o->m[8] = 1.0f - (xx + yy);
    matUntransform(&b->angVel, &b->rot, &b->angMom);
}

// Lets a force and a torque work on the body for `dt`.
void bodyApplyForce(_body *b, Point3 force, Point3 torque, float dt)
{
    Quat spin;
    spin.x = b->angVel.x;
    spin.y = b->angVel.y;
    spin.z = b->angVel.z;
    spin.w = 0.0f;
    Quat turn;
    quatMul(&turn, &spin, &b->quat);
    float half = dt * 0.5f;
    b->quat.w += turn.w * half;
    b->quat.x += turn.x * half;
    b->quat.y += turn.y * half;
    b->quat.z += turn.z * half;
    force *= dt;
    b->vel += force;
    torque *= dt;
    b->angMom += torque;
    updateMatrices(b);
}

float computeDelAccel(_body *b, Point3 *p, Point3 n)
{
    Point3 r;
    Point3 c1;
    Point3 l;
    Point3 c2;
    Point3 t1;
    Point3 t2;
    Point3 *pr = &r;
    float invMass = b->invMass;
    Point3 *pb = &b->pos;
    float ry = p->y - pb->y;
    float rx = p->x - pb->x;
    float rz = p->z - pb->z;
    pr->x = rx;
    r.z = rz;
    r.y = ry;
    t1.x = r.y * n.z - r.z * n.y;
    t1.y = r.z * n.x - pr->x * n.z;
    t1.z = pr->x * n.y - r.y * n.x;
    c1 = t1;
    Point3 *pl = &l;
    matUntransform(pl, &b->rot, &c1);
    t2.x = l.y * r.z - l.z * r.y;
    t2.y = l.z * pr->x - pl->x * r.z;
    t2.z = pl->x * r.y - l.y * pr->x;
    Point3 *pc = &c2;
    *pc = t2;
    return 1.0f / (invMass + (pc->x * n.x + c2.y * n.y + c2.z * n.z));
}

void bodyAddForce(_body *b, Point3 *p, Point3 *f, Point3 *forceSum, Point3 *torqueSum)
{
    Point3 r;
    Point3 t;
    Point3 c;
    Point3 *pb = &b->pos;
    forceSum->x += f->x;
    forceSum->y += f->y;
    forceSum->z += f->z;
    r.x = p->x - pb->x;
    r.y = p->y - pb->y;
    r.z = p->z - pb->z;
    c.x = r.y * f->z - r.z * f->y;
    c.y = r.z * f->x - r.x * f->z;
    c.z = r.x * f->y - r.y * f->x;
    Point3 *pt = &t;
    *pt = c;
    torqueSum->x += pt->x;
    torqueSum->y += t.y;
    torqueSum->z += t.z;
}

#ifdef NONMATCHING
// 150/353 aligned, same size (0x5d4), frame 0x580 matches: the loop shapes are retail's (including the two empty
// loops). Retail hoists 1.0f / M[k][k] out of the row loop and numbers the loop registers differently (t8 = n, t1/t6
// counters), which the plain division here does not reproduce.
extern const float D_0047FF28; // largest step ("infinity")

// Contact forces by driving each negative acceleration to zero (Baraff's incremental scheme): n constraints,
// acc[] = accelerations, A = n x n matrix (row-major), f[] = resulting forces. At most 16 constraints.
void findContactForces(int n, float *acc, float *A, float *f)
{
    int clamped[16];
    float *rows[16];
    float b[16];
    float M[16][16];
    float dx[16];
    float da[16];
    int i;
    int j;
    int k;
    for (i = 0; i < n; i++) {
        rows[i] = A + i * n;
        f[i] = 0;
        clamped[i] = 0;
    }
    for (int d = 0; d < n; d++) {
        if (acc[d] > 0.0f)
            continue;
        int next;
        do {
            // solve the system of the clamped constraints for the force direction
            int nc = 0;
            for (i = 0; i < d; i++) {
                if (clamped[i]) {
                    b[nc] = -rows[d][i];
                    nc++;
                }
            }
            int r = 0;
            for (i = 0; i < d; i++) {
                if (clamped[i]) {
                    int c = 0;
                    for (j = 0; j < d; j++) {
                        if (clamped[j]) {
                            M[r][c] = rows[i][j];
                            c++;
                        }
                    }
                    r++;
                }
            }
            // retail keeps two empty counting loops here (the matrix and b dumps of a debug build)
            for (i = 0; i < nc; i++)
                for (j = 0; j < nc; j++)
                    ;
            for (i = 0; i < nc; i++)
                ;
            for (k = 0; k < nc; k++) {
                for (i = k + 1; i < nc; i++) {
                    float m = M[i][k] / M[k][k];
                    for (j = k + 1; j < nc; j++)
                        M[i][j] -= M[k][j] * m;
                    b[i] -= b[k] * m;
                }
            }
            for (k = nc - 1; k >= 0; k--) {
                float v = b[k] / M[k][k];
                b[k] = v;
                for (i = k - 1; i >= 0; i--)
                    b[i] -= M[i][k] * v;
            }
            nc = 0;
            for (i = 0; i < d; i++) {
                if (clamped[i]) {
                    dx[i] = b[nc];
                    nc++;
                } else
                    dx[i] = 0.0f;
            }
            dx[d] = 1.0f;
            for (j = 0; j < n; j++) {
                float sum = 0.0f;
                for (k = 0; k <= d; k++)
                    sum += dx[k] * rows[j][k];
                da[j] = sum;
            }
            // largest step before something changes state
            float step = D_0047FF28;
            next = -1;
            if (da[d] > 0.0f) {
                next = d;
                step = -acc[d] / da[d];
            }
            for (i = 0; i < d; i++) {
                if (clamped[i]) {
                    if (f[i] < 0.0f) {
                        float s = -f[i] / dx[i];
                        if (s < step) {
                            step = s;
                            next = i;
                        }
                    }
                } else if (acc[i] < 0.0f) {
                    float s = -acc[i] / da[i];
                    if (s < step) {
                        step = s;
                        next = i;
                    }
                }
            }
            for (i = 0; i <= d; i++)
                f[i] += step * dx[i];
            for (i = 0; i < n; i++)
                acc[i] += step * da[i];
            clamped[next] = clamped[next] == 0;
        } while (next != d);
    }
}
#endif

void testFCF()
{
    F2 a = D_00483E78[0];
    F4 b = D_00463168;
    float c[4];
    findContactForces(2, a.v, b.v, c);
}
