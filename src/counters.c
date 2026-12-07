// Author: Ossian Franzén

#include "counters.h"
#include "dtekv-lib.h"

void clear_counters() {
    asm volatile (
        "csrw mcycle, x0\n\t"
        "csrw minstret, x0\n\t"
        "csrw mhpmcounter3, x0\n\t"
        "csrw mhpmcounter4, x0\n\t"
        "csrw mhpmcounter5, x0\n\t"
        "csrw mhpmcounter6, x0\n\t"
        "csrw mhpmcounter7, x0\n\t"
        "csrw mhpmcounter8, x0\n\t"
        "csrw mhpmcounter9, x0\n\t"
    );
}

void read_counters(Counters *counters) {
    asm (
        "csrr %0, mcycle\n\t"
        "csrr %1, minstret\n\t"
        "csrr %2, mhpmcounter3\n\t"
        "csrr %3, mhpmcounter4\n\t"
        "csrr %4, mhpmcounter5\n\t"
        "csrr %5, mhpmcounter6\n\t"
        "csrr %6, mhpmcounter7\n\t"
        "csrr %7, mhpmcounter8\n\t"
        "csrr %8, mhpmcounter9\n\t"
        :
        "=r"((*counters).cycles),
        "=r"((*counters).instret),
        "=r"((*counters).mem_inst),
        "=r"((*counters).icache_miss),
        "=r"((*counters).dcache_miss),
        "=r"((*counters).icache_stall),
        "=r"((*counters).dcache_stall),
        "=r"((*counters).hazard_stall),
        "=r"((*counters).alu_stall)
    );
}

void print_counters(Counters *counters) {
    print("Data Collected:\n\n");

    print("Machine Cycles: ");
    print_dec((*counters).cycles);
    print("\n");

    print("Machine Instructions Retired: ");
    print_dec((*counters).instret);
    print("\n");

    print("Memory Intructions Retired: ");
    print_dec((*counters).mem_inst);
    print("\n");

    print("Instruction Fetch Misses: ");
    print_dec((*counters).icache_miss);
    print("\n");

    print("Load/Store Misses: ");
    print_dec((*counters).dcache_miss);
    print("\n");

    print("Cycles Stalled for Instruction-Cache: ");
    print_dec((*counters).icache_stall);
    print("\n");

    print("Cycles Stalled for Data-Cache: ");
    print_dec((*counters).dcache_stall);
    print("\n");

    print("Cycles Stalled for Data Hazards: ");
    print_dec((*counters).hazard_stall);
    print("\n");

    print("Cycles Stalled for Expensive ALU Operations: ");
    print_dec((*counters).alu_stall);
    print("\n\n");

    print("Raw numbers in order:\n\n");

    print_dec((*counters).cycles);
    print("\n");
    print_dec((*counters).instret);
    print("\n");
    print_dec((*counters).mem_inst);
    print("\n");
    print_dec((*counters).icache_miss);
    print("\n");
    print_dec((*counters).dcache_miss);
    print("\n");
    print_dec((*counters).icache_stall);
    print("\n");
    print_dec((*counters).dcache_stall);
    print("\n");
    print_dec((*counters).hazard_stall);
    print("\n");
    print_dec((*counters).alu_stall);
    print("\n\n");
}