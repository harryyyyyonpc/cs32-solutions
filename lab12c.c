#include "hash_table.h"
#include <stdlib.h>
#include <assert.h>
#include <stdint.h>

int hash(h_key_t key){
    static uint64_t r1 = 0;
    static uint64_t r2 = 0;
    if(r1 == 0){
        r1 = oj_rand() | 1ULL;
        r2 = oj_rand();
    }
    uint64_t x = (uint64_t)key;
    x ^= x >> 33;
    x *= r1;
    x += r2;
    x ^= x >> 33;
    return (int)(x & 0x7fffffff);
}

static void rehash(hash_table *h, int newc){
    node **old = h->table;
    int oldc = h->c;
    node **nt = (node**)malloc(newc * sizeof(node*));
    for(int i = 0; i < newc; i++){
        nt[i] = NULL;
    }
    h->table = nt;
    h->c = newc;
    for(int i = 0; i < oldc; i++){
        node *cur = old[i];
        while(cur){
            node *nx = cur->next;
            int idx = (hash(cur->key) % h->c + h->c) % h->c;
            cur->next = h->table[idx];
            h->table[idx] = cur;
            cur = nx;
        }
    }
    free(old);
}

void h_set(hash_table *h, h_key_t key, h_val_t val){
    int idx = (hash(key) % h->c + h->c) % h->c;
    assert(0 <= idx && idx < h->c);
    for(node *curr = h->table[idx]; curr != NULL; curr = curr->next){
        if(curr->key == key){
            curr->val = val;
            return;
        }
    }
    node *nd = (node*)malloc(sizeof(node));
    nd->key = key;
    nd->val = val;
    nd->next = h->table[idx];
    h->table[idx] = nd;
    h->n += 1;
    if(h->n > h->c){
        rehash(h, h->c * 2);
    }
}

void h_del(hash_table *h, h_key_t key){
    int idx = (hash(key) % h->c + h->c) % h->c;
    assert(0 <= idx && idx < h->c);
    node *cur = h->table[idx];
    node *prev = NULL;
    while(cur){
        if(cur->key == key){
            if(prev == NULL){
                h->table[idx] = cur->next;
            } else {
                prev->next = cur->next;
            }
            free(cur);
            h->n -= 1;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
    assert(0);
}
