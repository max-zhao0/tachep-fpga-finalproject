#define NORMAL_COMPILER

#include <iostream>

#define ETA_SIZE 30
#define PHI_SIZE 60
#define N_CLUSTERS 8

#ifdef NORMAL_COMPILER
#include "calotrigger.cpp"
#endif

#ifndef NORMAL_COMPILER
void calotrigger(int regions[ETA_SIZE][PHI_SIZE], int clusters[N_CLUSTERS][4]);
#endif

int main() {
    int testRegions[ETA_SIZE][PHI_SIZE];
    int testClusters[N_CLUSTERS][4];

    for (int iEta = 0; iEta < ETA_SIZE; iEta++) {
        for (int iPhi = 0; iPhi < PHI_SIZE; iPhi++) {
            testRegions[iEta][iPhi] = 0;
        }
    }
    for (int iClus = 0; iClus < N_CLUSTERS; iClus++) {
        for (int iDim = 0; iDim < 4; iDim++) {
            testClusters[iClus][iDim] = -1;
        }
    }

    calotrigger(testRegions, testClusters);

    for (int iClus = 0; iClus < N_CLUSTERS; iClus++) {
        for (int iDim = 0; iDim < 4; iDim++) {
            std::cout << testClusters[iClus][iDim] << " ";
        }
        std::cout << std::endl;
    }

    return 0;
}