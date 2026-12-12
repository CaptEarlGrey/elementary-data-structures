#include "hash2.h"

item tombstone_marker = {-1, -1};
item *tombstone = &tombstone_marker;

item *create_item(int k, int v)
{
    item *newItem = malloc(sizeof(item));
    newItem->key = k;
    newItem->val = v;
    return newItem;
}

hash_t *create_hash()
{
    hash_t *newHash = malloc(sizeof(hash_t));
    newHash->table = calloc(TABLE_SIZE, sizeof(item *));
    return newHash;
}

//simple hash function: h(key) = key mod m
int hash_func_div(int k)
{
    return k % TABLE_SIZE;
}

//simple hash function: h(key) = floor(m * fractional_part(A * key))
//m: power of 2; k: between 0 and 1
int hash_func_multi(int k)
{
    double A = (sqrt(5) - 1) / 2;
    int m = pow(2, 10);
    return (int)floor(m * (k * A - floor(k * A))) % TABLE_SIZE;
}

//linear probing hash function
int probe_linear(int hashed, int i)
{
    return (hashed + i) % TABLE_SIZE;
}

//quadratic probing hash function
int probe_quadratic(int hashed, int i)
{
    return (hashed + i * (i + 1) / 2) % TABLE_SIZE;
}

void insert(hash_t *h, int k, int v,
     int (*hash_func)(int), int (*probe_func)(int, int))
{
    int base_hash = hash_func(k);
    for (int i = 0; i < TABLE_SIZE; i++){
        int hashed_key = probe_func(base_hash, i);
        if(h->table[hashed_key] == NULL || 
            h->table[hashed_key] != tombstone){
            h->table[hashed_key] = create_item(k, v);
            printf("Insertion success\n");
            return;
        }
    }
    printf("Insertion failed\n");
}

void hash_remove(hash_t *h, int k, 
    int (*hash_func)(int), int (*probe_func)(int, int))
{
    int base_hash = hash_func(k);
    for (int i = 0; i < TABLE_SIZE; i++){
        int hashed_key = probe_func(base_hash, i);
        if(h->table[hashed_key]->key == k){
            item *temp = h->table[hashed_key];
            h->table[hashed_key] = tombstone;
            free(temp);
            printf("Deletion success\n");
            return;
        }
    }
    printf("Deletion failed\n");
}

int search(hash_t *h, int k, 
    int (*hash_func)(int), int (*probe_func)(int, int))
{
    int base_hash = hash_func(k);
    for (int i = 0; i < TABLE_SIZE; i++){
        int hashed_key = probe_func(base_hash, i);
        if(h->table[hashed_key] == NULL)
            break; // not found
        if(h->table[hashed_key] != tombstone && 
            h->table[hashed_key]->key == k){
            printf("Search success\n");
            return h->table[hashed_key]->val;
        }
    }
    printf("Search failed\n");
    return -1;
}