// item::getValue (main/item), on its own.
#include "item.h"

#ifdef NONMATCHING
// 1430 of 1432, same size. Left: the branch on weaponKind == 5 at 0x001021C4, a plain one in retail with the call's 0 in its delay slot, ours is a likely one. Special: damageAttribute compares through a pointer to d->quantity (0x20(s0), s0 = d + 4, where the value is read from d + 0x26).
extern "C" float powf(float, float);
extern "C" char *strstr(const char *, const char *);

// `v` and a part of it more.
inline float raise(float v, float part) { return part * v + v; }

// The `k`th value of the attribute `type` of an item, 0 when it has none.
inline int damageAttribute(item::description *d, short *w, int type, int k = 0)
{
    int i;
    for (i = 0; i < 4; i++)
        if (w[16 + 4 * i] == type)
            return (&d->attributes[i].value)[k];
    return 0;
}

// What an attribute adds: a power of it, and `flat` when there is any.
#define ADD_WORTH(type, power, flat) value += powf(getAttribute(d, type), power) + (getAttribute(d, type) ? flat : 0.0f);

int item::getValue(description *d)
{
    static float typeScaleTab[7] = {1.1f, 0.85f, 0.85f, 1.1f, 1.0f, 1.0f, 1.0f};
    float base;
    float value;
    int lo, hi, i, j;
    short *w;

    if (d->entry->price > 0)
        return d->quantity * d->entry->price;
    base = 0.0f;
    w = &d->quantity;

    if (d->entry->category == 0 && d->entry->weaponKind != 5) {
        float mn, mx;

        getDamageRangeAll(d, &lo, &hi, 0);
        mn = lo;
        mx = hi;
        mn *= 0.465994f;
        mx *= 0.465994f;
        for (i = 0; i < 4; i++) {
            switch (d->attributes[i].type) {
            case 0x1D:
                mn += damageAttribute(d, w, 0x1D) * 0.01f * 2.0f * mn * 0.459002f;
                mx += damageAttribute(d, w, 0x1D, 1) * 0.01f * 2.0f * mx * 0.459002f;
                break;
            case 0x15:
                mn += damageAttribute(d, w, 0x15) * 0.455006f;
                mx += damageAttribute(d, w, 0x15, 1) * 0.455006f;
                break;
            case 0x16:
                mn += damageAttribute(d, w, 0x16) * 0.457002f;
                mx += damageAttribute(d, w, 0x16, 1) * 0.457002f;
                break;
            case 0x17:
                mn += damageAttribute(d, w, 0x17) * 0.444f;
                mx += damageAttribute(d, w, 0x17, 1) * 0.444f;
                break;
            case 0x26:
                mn += damageAttribute(d, w, 0x26) * 0.453001f;
                mx += damageAttribute(d, w, 0x26, 1) * 0.453001f;
                break;
            case 0x18:
                mn += damageAttribute(d, w, 0x18) * 0.452f;
                mx += damageAttribute(d, w, 0x18, 1) * 0.452f;
                break;
            case 0x19:
                mn += damageAttribute(d, w, 0x19) * 0.22f;
                mx += damageAttribute(d, w, 0x19, 1) * 0.22f;
                break;
            case 0x1B:
                mn += damageAttribute(d, w, 0x1B) * 1.271993f * mn * 0.01f;
                mx += damageAttribute(d, w, 0x1B, 1) * 1.271993f * mx * 0.01f;
                break;
            case 0x1F: {
                float t = damageAttribute(d, w, 0x1F) * 0.01f;
                mn += damageAttribute(d, w, 0x1F, 1) * t * 0.938997f;
                mx += damageAttribute(d, w, 0x1F, 2) * t * 0.938997f;
                break;
            }
            case 0x20: {
                float t = damageAttribute(d, w, 0x20) * 0.01f;
                mn += damageAttribute(d, w, 0x20, 1) * t * 0.953996f;
                mx += damageAttribute(d, w, 0x20, 2) * t * 0.953996f;
                break;
            }
            case 0x21: {
                float t = damageAttribute(d, w, 0x21) * 0.01f;
                mn += damageAttribute(d, w, 0x21, 1) * t * 145.0816f;
                mx += damageAttribute(d, w, 0x21, 1) * t * 145.0816f;
                break;
            }
            case 0x22: {
                float t = damageAttribute(d, w, 0x22) * 0.01f;
                mn += damageAttribute(d, w, 0x22, 1) * t * 1.018995f;
                mx += damageAttribute(d, w, 0x22, 2) * t * 1.018995f;
                break;
            }
            case 0x14:
                mn = raise(mn, getAttribute(d, 0x14) * 0.09f);
                mx = raise(mx, getAttribute(d, 0x14) * 0.09f);
                break;
            }
        }
        float t = typeScaleTab[d->entry->weaponKind];
        mn *= t;
        mx *= t;
        base = (mn + mx) * 0.5f - (mx - mn) * 0.1f;
    }
    if (d->entry->category == 1) {
        base = getArmorBonus(d) * 0.6f;
    } else if (d->entry->category == 2) {
        base = 5.0f;
    }

    value = powf(base, 1.95f);
    for (j = 0; j < 4; j++) {
        switch (d->attributes[j].type) {
        case 0:
            ADD_WORTH(0, 1.853973f, 0.0f)
            break;
        case 1:
            ADD_WORTH(1, 1.874942f, 0.0f)
            break;
        case 2:
            ADD_WORTH(2, 1.670979f, 0.0f)
            break;
        case 3:
            ADD_WORTH(3, 1.506976f, 0.0f)
            break;
        case 4:
            ADD_WORTH(4, 1.781993f, 0.0f)
            break;
        case 5:
            ADD_WORTH(5, 1.391993f, 66.0f)
            break;
        case 6:
            ADD_WORTH(6, 1.392998f, 66.0f)
            break;
        case 7:
            ADD_WORTH(7, 1.887978f, 66.0f)
            break;
        case 8:
            ADD_WORTH(8, 1.889985f, 66.0f)
            break;
        case 9:
            ADD_WORTH(9, 1.94099f, 66.0f)
            break;
        case 10:
            ADD_WORTH(10, 1.919994f, 66.0f)
            break;
        case 11:
            ADD_WORTH(11, 1.72899f, 53.0f)
            break;
        case 12:
            ADD_WORTH(12, 1.699988f, 53.0f)
            break;
        case 13:
            if (d->entry->category != 1) {
                ADD_WORTH(13, 0.753997f, 0.0f)
                break;
            }
            // on armor it counts as 26
        case 26:
            ADD_WORTH(26, 1.996988f, 48.0f)
            break;
        case 28:
            ADD_WORTH(28, 2.151992f, 67.0f)
            break;
        case 30:
            ADD_WORTH(30, 1.982983f, 80.0f)
            break;
        case 37:
            value = raise(value, getAttribute(d, 37) * 0.01f);
            break;
        }
    }
    value *= 40.0f;
    if (strstr(d->entry->name, "spear"))
        value *= 0.005f;
    return (int)(value + 0.5f) * d->quantity;
}
#endif
