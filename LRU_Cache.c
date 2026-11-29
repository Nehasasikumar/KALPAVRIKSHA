
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_DATA 1024

struct Node
{
    int key;
    char *data;
    struct Node *prev;
    struct Node *next;
    struct Node *hashNext;
};

struct Cache
{
    int capacity;
    int size;
    struct Node *head;
    struct Node *tail;
    struct Node **hashMap;
    int tableSize;
};

struct Cache *createCache(int capacity){
    struct Cache *cache = malloc(sizeof(struct Cache));
    if (cache == NULL) {
        return NULL;
    }
    cache->capacity = capacity;
    cache->size = 0;
    cache->head = NULL;
    cache->tail = NULL;
    cache->tableSize = capacity * 2 + 1;
    cache->hashMap = calloc(cache->tableSize, sizeof(struct Node *));
    if (cache->hashMap == NULL) {
        free(cache);
        return NULL;
    }
    return cache;
}

unsigned int hashFunction(int key, int tableSize){
    unsigned int value = (unsigned int)key;
    value ^= value >> 16;
    value *= 0x45d9f3b;
    value ^= value >> 16;
    return value % tableSize;
}

struct Node *searchNode(struct Cache *cache, int key){
    unsigned int index = hashFunction(key, cache->tableSize);
    struct Node *temp = cache->hashMap[index];
    while (temp != NULL) {
        if (temp->key == key) {
            return temp;
        }
        temp = temp->hashNext;
    }
    return NULL;
}

void insertHash(struct Cache *cache, struct Node *node){
    unsigned int index = hashFunction(node->key, cache->tableSize);
    node->hashNext = cache->hashMap[index];
    cache->hashMap[index] = node;
}

void deleteHash(struct Cache *cache, int key){
    unsigned int index = hashFunction(key, cache->tableSize);
    struct Node *temp = cache->hashMap[index];
    struct Node *prev = NULL;
    while (temp != NULL) {
        if (temp->key == key) {
            if (prev == NULL) {
                cache->hashMap[index] = temp->hashNext;
            } 
            else {
                prev->hashNext = temp->hashNext;
            }
            return;
        }
        prev = temp;
        temp = temp->hashNext;
    }
}

void removeNode(struct Cache *cache, struct Node *node){
    if (node->prev != NULL) {
        node->prev->next = node->next;
    } 
    else {
        cache->head = node->next;
    }
    if (node->next != NULL) {
        node->next->prev = node->prev;
    } 
    else {
        cache->tail = node->prev;
    }
    node->prev = NULL;
    node->next = NULL;
}

void addToFront(struct Cache *cache, struct Node *node){
    node->prev = NULL;
    node->next = cache->head;
    if (cache->head != NULL) {
        cache->head->prev = node;
    } else {
        cache->tail = node;
    }
    cache->head = node;
}

char *get(struct Cache *cache, int key){
    struct Node *node = searchNode(cache, key);
    if (node == NULL) {
        return NULL;
    }
    removeNode(cache, node);
    addToFront(cache, node);
    return node->data;
}

void put(struct Cache *cache, int key, char *value){
    struct Node *node = searchNode(cache, key);
    if (node != NULL) {
        char *newData = malloc(strlen(value) + 1);
        if (newData == NULL) {
            return;
        }
        strcpy(newData, value);
        free(node->data);
        node->data = newData;
        removeNode(cache, node);
        addToFront(cache, node);
        return;
    }
    if (cache->size == cache->capacity) {
        struct Node *lru = cache->tail;
        removeNode(cache, lru);
        deleteHash(cache, lru->key);
        free(lru->data);
        free(lru);
        cache->size--;
    }
    node = malloc(sizeof(struct Node));
    if (node == NULL) {
        return;
    }
    node->data = malloc(strlen(value) + 1);
    if (node->data == NULL) {
        free(node);
        return;
    }
    strcpy(node->data, value);
    node->key = key;
    node->prev = NULL;
    node->next = NULL;
    node->hashNext = NULL;
    addToFront(cache, node);
    insertHash(cache, node);
    cache->size++;
}

void freeCache(struct Cache *cache){
    if (cache == NULL) {
        return;
    }
    struct Node *temp = cache->head;
    while (temp != NULL) {
        struct Node *next = temp->next;
        free(temp->data);
        free(temp);
        temp = next;
    }
    free(cache->hashMap);
    free(cache);
}

int main(){
    struct Cache *cache = NULL;
    char command[20];
    char data[MAX_DATA];
    int capacity, key;
    while (scanf("%19s", command) == 1) {
        if (strcmp(command, "createCache") == 0) {
            scanf("%d", &capacity);
            if (cache != NULL) {
                freeCache(cache);
            }
            if (capacity <= 0) {
                cache = NULL;
                continue;
            }
            cache = createCache(capacity);
        } 
        else if (strcmp(command, "put") == 0) {
            scanf("%d %1023s", &key, data);
            if (cache != NULL) {
                put(cache, key, data);
            }
        } 
        else if (strcmp(command, "get") == 0) {
            scanf("%d", &key);
            if (cache != NULL) {
                char *result = get(cache, key);
                if (result != NULL) {
                    printf("%s\n", result);
                } 
                else {
                    printf("NULL\n");
                }
            } 
            else {
                printf("NULL\n");
            }
        } 
        else if (strcmp(command, "exit") == 0) {
            break;
        }
    }
    freeCache(cache);
    return 0;
}
