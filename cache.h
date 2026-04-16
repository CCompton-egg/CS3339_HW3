#ifndef CACHE_H
#define CACHE_H

#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

class Entry {
public:
    Entry() { valid = false; tag = 0; ref = 0; }
    bool valid;
    unsigned int tag;
    int ref;
};

class Cache {
public:
    Cache(int _num_entries, int _assoc);
    bool access(unsigned long addr); 

private:
    int assoc;
    int num_sets;
    int timer; 
    vector<vector<Entry>> sets; 
};

#endif