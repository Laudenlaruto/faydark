// Unit main/Container.
#include "gameobject.h"
#include "trigger.h"
#include "timer.h"

void objectAddToRunList(GameObject *obj);

// Started by a trigger: runs for the "time" tag's seconds, then does the actions of the id.
void Timer::msg_trigger(int id)
{
    objectAddToRunList(this);
    int t = findTagInt("time", 0);
    f50 = id;
    f4C = t * 60;
}

void Timer::msg_run()
{
    if (--f4C <= 0) {
        objectDoMyActions(this, f50);
        objectRemoveFromRunList(this);
    }
}
