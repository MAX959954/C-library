#include "hashmap.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define LOAD_FACTOR_THRESHOLD 0.75

static void hashmap_resize(HashMap* map);

static unsigned long hash_string(const char * str) {
    unsigned long hash = 5381;

    int c;

    while ((c  = (unsigned char)*str++)){
        hash = ((hash << 5) + hash) + c;
    }
    return  hash;
}

static Entry* create_entry(const char * key , int value) {
    Entry* entry = (Entry*)malloc(sizeof(Entry));
    entry->key = (char*)malloc(strlen(key) + 1);
    strcpy(entry->key , key);
    entry->value = value;
    entry->next = NULL;
    return entry;
}

HashMap* hashmap_create(size_t capacity){
    HashMap* map = (HashMap*)malloc(sizeof(HashMap));
    map->bucket_count = capacity > 0 ? capacity : 16;
    map->size = 0;
    map->buckets = (Entry**)calloc(map->bucket_count, sizeof(Entry*));
    return map;
}

void hashmap_put(HashMap * map ,  const char* key , int value){
    if ((double)map->size / map->bucket_count >= LOAD_FACTOR_THRESHOLD){
        hashmap_resize(map);
    }

    unsigned long index = hash_string(key) % map->bucket_count;
    Entry * current = map->buckets[index];

    while (current) {
        if (strcmp(current->key , key) == 0) {
            current->value = value;
            return;
        }
        current = current->next;
    }

    Entry* entry = create_entry(key, value);
    entry->next = map->buckets[index];
    map->buckets[index] = entry;
    map->size++;
}

int hashmap_get(HashMap * map , const char * key , int * out_value) {
    unsigned long index = hash_string(key) % map->bucket_count;
    Entry* current  = map->buckets[index];

    while (current) {
        if (strcmp(current->key , key) == 0){
            *out_value = current->value;
            return 1;
        }
        current = current->next;
    }
    return 0;
}

int hashmap_remove(HashMap * map  , const char* key){
    unsigned long index = hash_string(key) % map->bucket_count;

    Entry* current = map->buckets[index];
    Entry* prev = NULL;

    while (current) {
        if (strcmp(current->key , key) == 0) {
            if (prev) prev->next = current->next;
            else map->buckets[index] = current->next;
            free(current->key);
            free(current);
            map->size--;
            return 1;
        }
        prev = current;
        current = current->next;
    }
    return 0;
}

int hashmap_contains(HashMap * map , const char* key){
    int dummy;
    return hashmap_get(map , key , &dummy);
}

void hashmap_print(HashMap* map){
    printf("{");
    int first = 1;
    for (size_t i = 0 ; i < map->bucket_count; i++) {
        Entry* current = map->buckets[i];
        while (current) {
            if (!first) printf(", ");
            printf("\"%s\": %d", current->key , current->value);
            first = 0;
            current = current->next;
        }
    }
    printf("}\n");
}

static void hashmap_resize(HashMap* map) {
    size_t old_count = map->bucket_count;
    Entry** old_buckets = map->buckets;

    map->bucket_count *= 2;
    map->buckets = (Entry**)calloc(map->bucket_count , sizeof(Entry*));
    map->size = 0;

    for(size_t i = 0 ; i < old_count; i++) {
        Entry* current = old_buckets[i];
        while(current) {
            Entry* next = current->next;

            hashmap_put(map , current->key , current->value);
            free(current->key);
            free(current);
            current = next;
        }
    }
    free(old_buckets);
}

void hashmap_destroy(HashMap* map){
    for(size_t i = 0 ; i < map->bucket_count; i++ ){
        Entry* current = map->buckets[i];
        while (current) {
            Entry* next = current->next;
            free(current->key);
            free(current);
            current = next;
        }
    }
    free(map->buckets);
    free(map);
}
