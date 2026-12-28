// item::getPicName (main/item), on its own.
#include "gameobject.h"
#include "creature.h"

// The name of an item's picture for the race `size`: the last digits tell its magic; the circlets of cloth are pictures of helmets for some races.
void item::getPicName(char *out, int size, description *d)
{
    static char *raceArmorPrefix[10] = {
        (char *)D_00483728, (char *)D_00483730, (char *)D_00483738, (char *)D_00483740, (char *)D_00483748,
        (char *)D_00483750, (char *)D_00483758, (char *)D_00483760, (char *)D_00483768, (char *)D_00483770};
    char name[256];
    if (d->entry->texture)
        sprintf(name, D_00483778, d->entry->texture);
    else
        strcpy(name, globalItem[d->entry->proxyMeshId].name1);
    sprintf(out, D_00483780, name);
    if (d->entry->category == 0 && !(d->flags & (1LL << 34))) {
        int prefix = d->prefix;
        int look = 1;
        if (prefix != 0xFF)
            look = prefixTable[prefix].picVariantA;
        if (d->entry->weaponKind == 4)
            look = 1;
        if (prefix != 0xFF && (d->flags & 0x800000))
            look = prefixTable[prefix].picVariantC;
        if (strstr(d->entry->name, D_00483788))
            look = (d->entry->damageMin + d->entry->damageMax) % 18;
        if (look == 0)
            look = 1;
        if (d->entry->texture)
            sprintf(name, D_00483778, d->entry->texture);
        else
            strcpy(name, globalItem[d->entry->proxyMeshId].name1);
        sprintf(out, D_00483780, name);
        int kind = ((d->flags >> 11) + 1) & 0x1F;
        sprintf(out + strlen(out) - 5, D_00460640, kind, look);
    } else if (d->entry->category == 1) {
        if (d->entry->armorKind == 3)
            return;
        int small = size == 6 || size == 7;
        bool odd = size % 2;
        if (!strstr(d->entry->name, D_00483258)) {
            if (d->flags & 0x80000) {
                if (!odd && !small)
                    size = 6;
                else if (odd == 1 && !small)
                    size = 7;
            } else {
                if (!odd && small)
                    size = 0;
                else if (odd == 1 && small)
                    size = 1;
            }
        }
        if (strstr(d->entry->name, D_00483258) && (size == 6 || size == 7)) {
            int n;
            if (strstr(d->entry->name, D_00460650)) {
                sscanf(d->entry->name, D_00460660, &n);
                sprintf(name, D_00460670, n);
            } else if (strstr(d->entry->name, D_00460688)) {
                sscanf(d->entry->name, D_00460698, &n);
                sprintf(name, D_004606A8, n);
            } else {
                sscanf(d->entry->name, D_004606C0, &n);
                sprintf(name, D_004606D0, n);
            }
        }
        sprintf(out, D_00483790, raceArmorPrefix[size], name);
        int prefix = d->prefix;
        int look = prefixTable[prefix].picVariantB;
        if (strstr(d->entry->name, D_00483788))
            look = getValue(d) % 4;
        if (prefix == 0xFF)
            look = 1;
        sprintf(out + strlen(out) - 4, D_00483798, look);
    } else {
        if (strstr(out, D_004837A0)) {
            sprintf(out + strlen(out) - 5, D_00483798, (int)(((d->flags >> 11) + 1) & 0x1F));
        }
    }
}
