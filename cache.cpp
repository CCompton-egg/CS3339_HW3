#include "cache.h"

Cache::Cache(int _num_entries, int _assoc) {
    assoc = _assoc;
    num_sets = _num_entries / _assoc;
    timer = 0;

    sets.resize(num_sets, vector<Entry>(assoc));
}

bool Cache::access(unsigned long addr) {
    timer++; 
    int index = addr % num_sets;
    unsigned int tag = addr / num_sets;

    for (int i = 0; i < assoc; i++) {
        if (sets[index][i].valid && sets[index][i].tag == tag) {
            sets[index][i].ref = timer; 
            return true; 
        }
    }

    int lru_way = 0;
    int oldest_time = sets[index][0].ref;

    for (int i = 0; i < assoc; i++) {
        if (!sets[index][i].valid) {
            lru_way = i;
            break;
        }
        if (sets[index][i].ref < oldest_time) {
            oldest_time = sets[index][i].ref;
            lru_way = i;
        }
    }

    sets[index][lru_way].valid = true;
    sets[index][lru_way].tag = tag;
    sets[index][lru_way].ref = timer;
    return false;
}