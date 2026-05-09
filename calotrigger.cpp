#define ETA_SIZE 30
#define PHI_SIZE 60
#define N_CLUSTERS 8
#define MAX_RADIUS 3

#include "src/clustering.hpp"

void calotrigger(int regions[ETA_SIZE][PHI_SIZE], int clusters[N_CLUSTERS][4]) {
    int paddedRegions[ETA_SIZE + 2*MAX_RADIUS][PHI_SIZE + 2*MAX_RADIUS];
    padRegions(regions, paddedRegions);

    clustering(paddedRegions, clusters);
}