// Author: Ossian Franzén

#ifndef COUNTERS_H
#define COUNTERS_H

typedef struct {
    unsigned int cycles;
    unsigned int instret;
    unsigned int mem_inst;
    unsigned int icache_miss;
    unsigned int dcache_miss;
    unsigned int icache_stall;
    unsigned int dcache_stall;
    unsigned int hazard_stall;
    unsigned int alu_stall;
} Counters;

void clear_counters(void);
void read_counters(Counters *counters);
void print_counters(Counters *counters);

#endif