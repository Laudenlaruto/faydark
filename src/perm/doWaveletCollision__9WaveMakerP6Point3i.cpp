// 97/152 aligned, same size: the shape is retail's (reversed counting loop, off.x/pos.x through pointers); what is left is
// the order of the five random draws' conversions and the float register numbers.
void WaveMaker::doWaveletCollision(Point3 *at, int type)
{
    ParticleDef *def;
    float lift, speed;
    int count;
    int word = type >> 5;
    int mask = 1 << (type & 31);
    if (splashInfoBits[word] & mask) {
        def = &waveSplashBig;
        speed = 38.0f;
        lift = 9.0f;
        count = 0x38;
    } else {
        def = &waveSplashSmall;
        speed = 15.0f;
        lift = 2.0f;
        count = 0x1C;
    }
    Point3 vel;
    Point3 shown;
    Point3 pos;
    Point3 off;
    Point3 *poff = &off;
    Point3 *ppos = &pos;
    for (int i = 0; i < count; i++) {
        poff->x = (OBJ_RAND01() - 0.5f) * 25.0f;
        off.y = (OBJ_RAND01() - 0.5f) * 25.0f;
        off.z = lift;
        PERM_LINESWAP(
        vel.x = (OBJ_RAND01() - 0.5f) * 15.0f;
        vel.y = (OBJ_RAND01() - 0.5f) * 15.0f;
        vel.z = OBJ_RAND01() * speed;
        )
        PERM_LINESWAP(
        pos.y = at->y + off.y;
        ppos->x = at->x + poff->x;
        pos.z = at->z + lift;
        )
        shown = pos;
        P_AddParticle(def, &shown, &vel, 0.0f);
    }
}
