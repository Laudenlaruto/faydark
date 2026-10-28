/* main/setup_kbd_device: keyboard/mouse device support. */

typedef struct {
    char pad00[0x24];
    short eventHead;            /* 0x24 */
    short eventTail;            /* 0x26 */
} event_list;

typedef struct {
    char pad00[0x20];
    int x;                      /* 0x20 */
    int y;                      /* 0x24 */
    char pad28[0x3C - 0x28];
    short buttons;              /* 0x3C */
} mouse_state;

void initialise_event_list(event_list *list)
{
    list->eventTail = 0;
    list->eventHead = 0;
}

void initialise_mouse(mouse_state *m)
{
    m->x = 0;
    m->y = 0;
    m->buttons = 0;
}
