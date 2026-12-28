#include "bsafe.h"

int B_ItemEqual(ITEM *item1, ITEM *item2)
{
  int equal = 0;

  if (item1->len == item2->len)
    equal = (T_memcmp(item1->data, item2->data, item1->len) == 0);
  return (equal);
}

void ResizeContextConstructor(RESIZE_CONTEXT *context)
{
  context->Destructor = NULL;
  T_memset((POINTER)context, 0, sizeof(*context));
}

void ResizeContextDestructor(RESIZE_CONTEXT *context)
{
  if (context->Destructor != NULL)
    context->Destructor(context->context);
  T_memset(context->context, 0, context->size);
  context->size = 0;
  T_free(context->context);
}

int ResizeContextMakeNewContext(RESIZE_CONTEXT *context, unsigned int size)
{
  if (context->Destructor != NULL)
    context->Destructor(context->context);
  if (context->size == size)
    return (0);
  T_memset(context->context, 0, context->size);
  if ((context->context = T_realloc(context->context, size)) == NULL) {
    context->size = 0;
    return (BE_ALLOC);
  }
  context->size = size;
  return (0);
}
