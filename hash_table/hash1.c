#include "hash1.h"

node *create_node(int k, int v)
{
    node *newNode = malloc(sizeof(node));
    newNode->key = k;
    newNode->val = v;
    newNode->next = NULL;
    return newNode;
}

hash_t *create_hash()
{
    hash_t *newHash = malloc(sizeof(hash_t));
    newHash->table = calloc(TABLE_SIZE, sizeof(node *));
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

void insert(hash_t *h, int k, int v, int (*hash_func)(int))
{
    int hashed_key = hash_func(k);
    node *n = create_node(k, v);
    node *curr = h->table[hashed_key];
    if(curr == NULL){
        h->table[hashed_key] = n;
        return;
    }
    while(curr != NULL){
        if(curr->next == NULL){
            curr->next = n;
            break;
        }
        curr = curr->next;
    }
}

void hash_remove(hash_t *h, int k, int (*hash_func)(int))
{
    int hashed_key = hash_func(k);
    node *curr = h->table[hashed_key];
    node *prev = NULL;
    while(curr != NULL){
        if(curr->key == k){
            if(prev == NULL){
                free(curr);
                h->table[hashed_key] = NULL;
                return;
            }
            prev->next = curr->next;
            free(curr);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    printf("Key invalid, deletion failed\n");
}

int search(hash_t *h, int k, int (*hash_func)(int))
{
    int hashed_key = hash_func(k);
    node *curr = h->table[hashed_key];
    while(curr != NULL){
        if(curr->key == k)
            return curr->val;
        curr = curr->next;
    }
    printf("Key invalid, value not found\n");
    return -1;
}