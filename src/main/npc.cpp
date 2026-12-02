// Unit main/NPC: nothing decompiled yet.
//
// NPC::msg_save (0x2331A0) matches with the body below once gameobject.h's `class NPC` declares
// `int msg_save(char *buf);`, but that declaration changes the data creature.cpp and gameobject.cpp emit
// (vtable/typeinfo: the image comes out 3880 bytes short before atanhi), so it is not listed.
//
//   int NPC::msg_save(char *buf)
//   {
//       char *start = buf;
//       *(int *)buf = objectSaveAddToStringPool(lumpName);
//       buf += 4;
//       *(int *)buf = objectSaveAddToStringPool((char *)this + 0x3E0);
//       buf += 4;
//       *(int *)buf = objectSaveAddToStringPool((char *)this + 0x400);
//       buf += 4;
//       *(int *)buf = *(short *)((char *)this + 0x42A);
//       buf += 4;
//       *(int *)buf = chunkSet;
//       buf += 4;
//       *(float *)buf = moveSpeed;
//       buf += 4;
//       return buf - start;
//   }
