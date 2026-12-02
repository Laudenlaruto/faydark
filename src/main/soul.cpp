// Unit main/Soul.
#include "soul.h"

// On trigger 0 it goes to state 10 with its processing flag cleared for the change.
void Soul::msg_trigger(int id)
{
    if (id != 0)
        return;
    char saved = processing;
    processing = 0;
    setState(10);
    processing = saved;
}
