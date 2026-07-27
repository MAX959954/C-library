#ifndef HASHMAP_H
#define HASHMAP_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Entry {
    char* key;
    int value;
    struct Entry* next;
} Entry;

typedef struct HashMap {
    Entry**  buckets;
    size_t bucket_count;
    size_t size;
} HashMap;


HashMap* hashmap_create(size_t capacity);
void hashmap_put(HashMap * map ,  const char* key , int value);
int hashmap_get(HashMap * map , const char* key , int * out_value);
int hashmap_remove(HashMap * map  , const char* key);

int hashmap_contains(HashMap * map , const char* key);
void hashmap_print(HashMap* map);
void hashmap_destroy(HashMap* map);

#ifdef __cplusplus
}
#endif

#endif
