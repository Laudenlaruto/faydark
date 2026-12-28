#include "bsafe.h"

#define UE_ALLOC 600

typedef B_MEMORY_POOL U_MEM_POOL;

static int AdoptHelper(U_MEM_POOL *, unsigned int, POINTER, void (*)());
static B_ALLOCED_OBJECT *FindAllocedObject(U_MEM_POOL *, POINTER);

int U_MemPoolCreate(U_MEM_POOL **pool)
{
  if ((*pool = (U_MEM_POOL *)T_malloc(sizeof(**pool))) == NULL)
    return (UE_ALLOC);
  T_memset((POINTER)*pool, 0, sizeof(**pool));
  return (0);
}

int U_MemPoolDestroy(U_MEM_POOL **pool)
{
  U_MemPoolReset(*pool, 0);
  T_free((POINTER)(*pool)->list);
  T_free((POINTER)*pool);
  *pool = NULL;
  return (0);
}

int U_MemPoolZeroAndDestroy(U_MEM_POOL **pool)
{
  U_MemPoolReset(*pool, 1);
  T_free((POINTER)(*pool)->list);
  T_free((POINTER)*pool);
  *pool = NULL;
  return (0);
}

void U_MemPoolReset(U_MEM_POOL *pool, int zero)
{
  B_ALLOCED_OBJECT *object = pool->list;
  unsigned int count = pool->count;

  while (count-- > 0) {
    if (object->object != NULL) {
      if (object->DeleteFunction != NULL)
        object->DeleteFunction(object->object);
      else {
        if (zero)
          T_memset(object->object, 0, object->size);
        T_free(object->object);
      }
      object->object = NULL;
    }
    object++;
  }
  pool->count = 0;
}

int U_MemPoolMalloc(U_MEM_POOL *pool, unsigned int size, POINTER *object)
{
  int status;

  if ((*object = T_malloc(size)) == NULL)
    return (UE_ALLOC);
  if ((status = U_MemPoolAdoptBuffer(pool, size, *object)) != 0)
    T_free(*object);
  return (status);
}

int U_MemPoolMallocAndZero(U_MEM_POOL *pool, unsigned int size, POINTER *object)
{
  int status;

  if ((status = U_MemPoolMalloc(pool, size, object)) != 0)
    return (status);
  T_memset(*object, 0, size);
  return (0);
}

int U_MemPoolMallocAndCopy(U_MEM_POOL *pool, unsigned int size, POINTER data, POINTER *object)
{
  int status;

  if ((status = U_MemPoolMalloc(pool, size, object)) != 0)
    return (status);
  T_memcpy(*object, data, size);
  return (0);
}

int U_MemPoolAdoptBuffer(U_MEM_POOL *pool, unsigned int size, POINTER object)
{
  return (AdoptHelper(pool, size, object, NULL));
}

int U_MemPoolRealloc(U_MEM_POOL *pool, unsigned int size, POINTER *object)
{
  B_ALLOCED_OBJECT *allocedObject;
  POINTER newObject;

  if (*object == NULL)
    return (U_MemPoolMalloc(pool, size, object));
  if ((allocedObject = FindAllocedObject(pool, *object)) == NULL || allocedObject->DeleteFunction != NULL)
    return (UE_ALLOC);
  if ((newObject = T_malloc(size)) == NULL)
    return (UE_ALLOC);
  T_memcpy(newObject, *object, (size < allocedObject->size) ? size : allocedObject->size);
  T_memset(*object, 0, allocedObject->size);
  T_free(*object);
  *object = newObject;
  allocedObject->object = newObject;
  allocedObject->size = size;
  return (0);
}

int U_MemPoolZeroAndFree(U_MEM_POOL *pool, POINTER *object)
{
  B_ALLOCED_OBJECT *allocedObject;

  if ((allocedObject = FindAllocedObject(pool, *object)) == NULL)
    return (UE_ALLOC);
  if (allocedObject->DeleteFunction != NULL)
    allocedObject->DeleteFunction(allocedObject->object);
  else {
    T_memset(*object, 0, allocedObject->size);
    T_free(*object);
  }
  allocedObject->object = NULL;
  *object = NULL;
  return (0);
}

int U_MemPoolFree(U_MEM_POOL *pool, POINTER *object)
{
  B_ALLOCED_OBJECT *allocedObject;

  if ((allocedObject = FindAllocedObject(pool, *object)) == NULL)
    return (UE_ALLOC);
  if (allocedObject->DeleteFunction != NULL)
    allocedObject->DeleteFunction(allocedObject->object);
  else
    T_free(*object);
  allocedObject->object = NULL;
  *object = NULL;
  return (0);
}

int U_MemPoolAdoptObject(U_MEM_POOL *pool, POINTER object, void (*DeleteFunction)())
{
  return (AdoptHelper(pool, 0, object, DeleteFunction));
}

static int AdoptHelper(U_MEM_POOL *pool, unsigned int size, POINTER object, void (*DeleteFunction)())
{
  B_ALLOCED_OBJECT *newList;
  unsigned int newMax;

  if (pool->count + 1 > pool->max) {
    newMax = pool->count + 10;
    if ((newList = (B_ALLOCED_OBJECT *)T_malloc(newMax * sizeof(*newList))) == NULL)
      return (UE_ALLOC);
    T_memcpy((POINTER)newList, (POINTER)pool->list, pool->count * sizeof(*newList));
    T_free((POINTER)pool->list);
    pool->list = newList;
    pool->max = newMax;
  }
  pool->list[pool->count].object = object;
  pool->list[pool->count].size = size;
  pool->list[pool->count++].DeleteFunction = DeleteFunction;
  return (0);
}

static B_ALLOCED_OBJECT *FindAllocedObject(U_MEM_POOL *pool, POINTER object)
{
  B_ALLOCED_OBJECT *allocedObject;
  unsigned int count;

  if (object == NULL)
    return (NULL);
  allocedObject = pool->list;
  count = pool->count;
  while (count-- > 0) {
    if (allocedObject->object == object)
      return (allocedObject);
    allocedObject++;
  }
  return (NULL);
}
