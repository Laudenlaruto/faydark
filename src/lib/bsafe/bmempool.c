#include "bsafe.h"

void B_MemoryPoolConstructor(B_MEMORY_POOL *pool)
{
  T_memset((POINTER)pool, 0, sizeof(*pool));
}

void B_MemoryPoolDestructor(B_MEMORY_POOL *pool)
{
  B_MemoryPoolReset(pool);
  T_free((POINTER)pool->list);
}

void B_MemoryPoolReset(B_MEMORY_POOL *pool)
{
  B_ALLOCED_OBJECT *object = pool->list;
  unsigned int count = pool->count;

  while (count-- > 0) {
    if (object->object != NULL) {
      if (object->DeleteFunction != NULL)
        object->DeleteFunction(object->object);
      else {
        T_memset(object->object, 0, object->size);
        T_free(object->object);
      }
      object->object = NULL;
    }
    object++;
  }
  pool->count = 0;
}

int B_MemoryPoolAlloc(B_MEMORY_POOL *pool, POINTER *object, unsigned int size)
{
  if ((*object = T_malloc(size)) == NULL)
    return (BE_ALLOC);
  return (B_MemoryPoolAdoptData(pool, object, size));
}

int B_MemoryPoolAllocAndCopy(B_MEMORY_POOL *pool, POINTER *object, POINTER data, unsigned int size)
{
  int status;

  if ((status = B_MemoryPoolAlloc(pool, object, size)) != 0)
    return (status);
  T_memcpy(*object, data, size);
  return (0);
}

int B_MemoryPoolAdoptData(B_MEMORY_POOL *pool, POINTER *object, unsigned int size)
{
  int status;

  if ((status = B_MemoryPoolAdoptHelper(pool, *object, size, NULL)) == 0)
    return (status);
  T_memset(*object, 0, size);
  T_free(*object);
  *object = NULL;
  return (status);
}

int B_MemoryPoolAdoptHelper(B_MEMORY_POOL *pool, POINTER object, unsigned int size, void (*DeleteFunction)())
{
  B_ALLOCED_OBJECT *newList;
  unsigned int newMax;

  if (pool->count + 1 > pool->max) {
    newMax = pool->count + 10;
    if ((newList = (B_ALLOCED_OBJECT *)T_malloc(newMax * sizeof(*newList))) == NULL)
      return (BE_ALLOC);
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

int B_MemoryPoolRealloc(B_MEMORY_POOL *pool, POINTER *object, unsigned int size)
{
  B_ALLOCED_OBJECT *allocedObject;
  POINTER newObject;

  allocedObject = B_MemoryPoolFindAllocedObject(pool, *object);
  if ((*object = newObject = T_realloc(*object, size)) == NULL) {
    if (allocedObject != NULL)
      allocedObject->object = NULL;
    return (BE_ALLOC);
  }
  if (allocedObject == NULL)
    return (B_MemoryPoolAdoptData(pool, object, size));
  allocedObject->object = newObject;
  allocedObject->size = size;
  return (0);
}

void B_MemoryPoolFree(B_MEMORY_POOL *pool, POINTER *object)
{
  B_ALLOCED_OBJECT *allocedObject;

  if ((allocedObject = B_MemoryPoolFindAllocedObject(pool, *object)) != NULL) {
    if (allocedObject->DeleteFunction != NULL)
      allocedObject->DeleteFunction(allocedObject->object);
    else {
      T_memset(*object, 0, allocedObject->size);
      T_free(*object);
    }
    allocedObject->object = NULL;
  }
  *object = NULL;
}

B_ALLOCED_OBJECT *B_MemoryPoolFindAllocedObject(B_MEMORY_POOL *pool, POINTER object)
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
