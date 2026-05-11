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

int abs(int x) {
    return x < 0 ? -x : x;
}

void addCluster(int regions[ETA_SIZE][PHI_SIZE], int iEta, int iPhi, int radius) {
    int peak = 2*radius + 1;
    for (int deltaEta = -radius; deltaEta <= radius; deltaEta++) {
        for (int deltaPhi = -radius; deltaPhi <= radius; deltaPhi++) {
            regions[iEta + deltaEta][iPhi + deltaPhi] += peak - abs(deltaEta) - abs(deltaPhi);
        }
    }
}

void printRegions(int regions[ETA_SIZE][PHI_SIZE]) {
    for (int iEta = 0; iEta < ETA_SIZE; iEta++) {
        for (int iPhi = 0; iPhi < PHI_SIZE; iPhi++) {
            std::cout << regions[iEta][iPhi] << " ";
        }
        std::cout << std::endl;
    }
}

void printClusters(int clusters[N_CLUSTERS][4]) {
    std::cout << "eta\tphi\tradius\tenergy" << std::endl;
    for (int iClus = 0; iClus < N_CLUSTERS; iClus++) {
        if (clusters[iClus][0] < 0) {
            break;
        }
        for (int iDim = 0; iDim < 4; iDim++) {
            std::cout << clusters[iClus][iDim] << "\t";
        }
        std::cout << std::endl;
    }
}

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

    addCluster(testRegions, 6, 8, 1);
    addCluster(testRegions, 12, 30, 2);
    addCluster(testRegions, 20, 20, 3);

    int expected[3][4] = {
        {20, 20, 3, 175},
        {12, 30, 3,  65},
        {6,   8, 3,  15}
    };

#ifdef NORMAL_COMPILER
    printRegions(testRegions);
#endif

    calotrigger(testRegions, testClusters);

#ifdef NORMAL_COMPILER
    std::cout << std::endl;
    printClusters(testClusters);
#endif

    for (int iClus = 0; iClus < 3; iClus++) {
        for (int iDim = 0; iDim < 4; iDim++) {
            if (expected[iClus][iDim] != testClusters[iClus][iDim]) {
                std::cout << "FAIL: cluster " << iClus << " dim " << iDim
                          << " expected " << expected[iClus][iDim]
                          << " got " << testClusters[iClus][iDim] << std::endl;
                return 1;
            }
        }
    }

    std::cout << "ALL TESTS PASSED" << std::endl;
    return 0;
}
