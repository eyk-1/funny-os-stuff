#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
    if(argc < 2) {
        fprintf(2, "Sleep needs an argument\n");
        exit(1);
    }   
    int i = atoi(argv[1]); // how many ticks it must sleep for
    if(i <= 0) {
        fprintf(2, "Sleep timer cannot be below 0 or 0\n");
        exit(1);
    }
    pause(i);
    exit(0);
}