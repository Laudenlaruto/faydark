// VICollBuffer: setting one up, and its vertices.
#include "vimath.h"
#include "vicollide.h"

int VICollBuffer::Init(VICollBufferType newType, int newFaces, int newStrips, int newVertices)
{
    facesMax = newFaces;
    stripsMax = newStrips;
    verticesMax = newVertices;
    type = newType;
    if (newType == COLLBUFFER_VGF)
        type = COLLBUFFER_PACKVGF;
    if (CalcDataSize() < 0 || Allocate() < 0)
        return -1;
    faces = (Face *)(data + (int)faces);
    strips = (Strip *)(data + (int)strips);
    vertices = (VIVect3 *)(data + (int)vertices);
    return 0;
}

int VICollBuffer::Vertex(VIVect3 &v)
{
    if (type != COLLBUFFER_V)
        return -1;
    ((VIVect3 *)vertices)[numVertices] = v;
    numVertices++;
    strips[numStrips].count++;
    return 0;
}

int VICollBuffer::End()
{
    switch (type) {
    case COLLBUFFER_V:
        faces[numFaces].strips++;
        faces[numFaces].vertices += strips[numStrips].count;
        numStrips++;
        break;
    case COLLBUFFER_PACKV:
        faces[numFaces].strips++;
        faces[numFaces].vertices += strips[numStrips].count;
        numStrips++;
        break;
    case COLLBUFFER_PACKVGF:
        faces[numFaces].strips++;
        faces[numFaces].vertices += strips[numStrips].count;
        numStrips++;
        break;
    default:
        return -1;
    }
    return 0;
}
