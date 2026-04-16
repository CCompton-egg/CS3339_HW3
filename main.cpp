#include <iostream>
#include <fstream>
#include <string>
#include "cache.h"

using namespace std;

int main(int argc, char* argv[]) {
    //check for 4 arguments
    if (argc < 4) {
        cout << "Usage: ./cache_sim num_entries associativity filename" << endl;
        return 1;
    }
    
    //change argument strings to integers
    int num_entries = stoi(argv[1]);
    int associativity = stoi(argv[2]);
    string input_filename = argv[3];

    //Initialize the cache based on the parameter
    Cache myCache(num_entries, associativity);

    ifstream infile(input_filename);
    ofstream outfile("cache_sim_output");
    
    unsigned long addr;
    // Read addresses from the input file, access the cache, and write results to output file
    while (infile >> addr) {
        bool isHit = myCache.access(addr);
        outfile << addr << " : " << (isHit ? "HIT" : "MISS") << endl;
    }

    infile.close();
    outfile.close();
    return 0;
}