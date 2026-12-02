// Unit main/MummyKing: nothing decompiled yet.
//
// MummyKing::bSpawnSnake (0x23BFA0) matches with this body, but it cannot be declared yet: giving the empty
// `class MummyKing` in creature.h any member changes how creature.cpp emits typeid(MummyKing) and shifts
// msg_poke by 8 bytes.
//
//   int MummyKing::bSpawnSnake()
//   {
//       if (*(int *)((char *)this + 0x46C) >= stunStart)
//           return 0;
//       for (int i = 0; i < nmPlayers; i++) {
//           if (*(int *)((char *)this + 0x470 + i * 4) == 0)
//               return 1;
//       }
//       return 0;
//   }
