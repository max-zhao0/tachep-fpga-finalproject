#define ETA_SIZE 30
#define PHI_SIZE 60
#define N_CLUSTERS 8
#define MAX_RADIUS 3

void padRegions(int regions[ETA_SIZE][PHI_SIZE], int paddedRegions[ETA_SIZE + 2*MAX_RADIUS][PHI_SIZE + 2*MAX_RADIUS]) {
    for (int iEta = 0; iEta < ETA_SIZE; iEta++) {
        for (int iPhi = 0; iPhi < PHI_SIZE; iPhi++) {
            paddedRegions[iEta + MAX_RADIUS][iPhi + MAX_RADIUS] = regions[iEta][iPhi];
        }
    }
    for (int iEta = 0; iEta < MAX_RADIUS; iEta++) {
        for (int iPhi = 0; iPhi < PHI_SIZE + 2*MAX_RADIUS; iPhi++) {
            paddedRegions[iEta][iPhi] = 0;
            paddedRegions[iEta + MAX_RADIUS + ETA_SIZE][iPhi] = 0;
        }
    }
    for (int iEta = 0; iEta < ETA_SIZE; iEta++) {
        for (int iPhi = 0; iPhi < MAX_RADIUS; iPhi++) {
            paddedRegions[iEta + MAX_RADIUS][iPhi] = regions[iEta][PHI_SIZE - MAX_RADIUS + iPhi];
            paddedRegions[iEta + MAX_RADIUS][MAX_RADIUS + PHI_SIZE + iPhi] = regions[iEta][iPhi];
        }
    }
}

bool isLocalMaximum(int paddedRegions[ETA_SIZE + 2*MAX_RADIUS][PHI_SIZE + 2*MAX_RADIUS], int iEta, int iPhi) {
    int center = paddedRegions[iEta][iPhi];
    for (int deltaEta = -1; deltaEta <= 1; deltaEta++) {
        for (int deltaPhi = -1; deltaPhi <= 1; deltaPhi++) {
            if (deltaEta == 0 && deltaPhi == 0) continue;
            int neighbor = paddedRegions[iEta + deltaEta][iPhi + deltaPhi];
            if (center < neighbor) return false;
            if (center == neighbor) {
                int nEta = iEta + deltaEta;
                int nPhi = iPhi + deltaPhi;
                if (nEta < iEta) return false;
                if (nEta == iEta && nPhi < iPhi) return false;
            }
        }
    }
    return true;
}

void calculateRadiusAndEnergy(int paddedRegions[ETA_SIZE + 2*MAX_RADIUS][PHI_SIZE + 2*MAX_RADIUS], int iEta, int iPhi, int* radius, int* energy) {
    int totEnergy = paddedRegions[iEta][iPhi];
    for (int testRad = 1; testRad <= 3; testRad++) {
        bool ringValid = true;

        // Check and accumulate left/right phi edges (full column, includes corners)
        // Each boundary cell compared against its direct outer neighbour only
        for (int deltaEta = -testRad; deltaEta <= testRad; deltaEta++) {
            int edgeEta      = iEta + deltaEta;
            int rightEdgePhi = iPhi + testRad;
            int leftEdgePhi  = iPhi - testRad;
            if (
                (paddedRegions[edgeEta][rightEdgePhi] < paddedRegions[edgeEta][rightEdgePhi + 1]) ||
                (paddedRegions[edgeEta][leftEdgePhi]  < paddedRegions[edgeEta][leftEdgePhi  - 1])
            ) {
                ringValid = false;
                break;
            }
            totEnergy += paddedRegions[edgeEta][rightEdgePhi] + paddedRegions[edgeEta][leftEdgePhi];
        }

        if (!ringValid) break;

        // Check and accumulate top/bottom eta edges (interior only, corners already counted)
        // Each boundary cell compared against its direct outer neighbour only
        for (int deltaPhi = -testRad + 1; deltaPhi <= testRad - 1; deltaPhi++) {
            int edgePhi    = iPhi + deltaPhi;
            int topEdgeEta = iEta + testRad;
            int botEdgeEta = iEta - testRad;
            if (
                (paddedRegions[topEdgeEta][edgePhi] < paddedRegions[topEdgeEta + 1][edgePhi]) ||
                (paddedRegions[botEdgeEta][edgePhi] < paddedRegions[botEdgeEta - 1][edgePhi])
            ) {
                ringValid = false;
                break;
            }
            totEnergy += paddedRegions[topEdgeEta][edgePhi] + paddedRegions[botEdgeEta][edgePhi];
        }

        if (!ringValid) break;

        *radius = testRad;
        *energy = totEnergy;
    }
}

void copyArray4(int a[4], int b[4]) {
    for (int iDim = 0; iDim < 4; iDim++) {
        b[iDim] = a[iDim];
    }
}

void insertSorted(int c[4], int clusters[N_CLUSTERS][4]) {
    int buffer[4];
    copyArray4(c, buffer);
    for (int iClus = 0; iClus < N_CLUSTERS; iClus++) {
        if (clusters[iClus][3] < buffer[3]) {
            int scratch[4];
            copyArray4(clusters[iClus], scratch);
            copyArray4(buffer, clusters[iClus]);
            copyArray4(scratch, buffer);
        }
    }
}

void clustering(int paddedRegions[ETA_SIZE + 2*MAX_RADIUS][PHI_SIZE + 2*MAX_RADIUS], int clusters[N_CLUSTERS][4]) {
    for (int iEta = MAX_RADIUS; iEta < ETA_SIZE + MAX_RADIUS; iEta++) {
        for (int iPhi = MAX_RADIUS; iPhi < PHI_SIZE + MAX_RADIUS; iPhi++) {
            if (isLocalMaximum(paddedRegions, iEta, iPhi)) {
                int radius = -1;
                int energy = -1;
                calculateRadiusAndEnergy(paddedRegions, iEta, iPhi, &radius, &energy);
                if (radius > 0) {
                    int newCluster[4] = {iEta - MAX_RADIUS, iPhi - MAX_RADIUS, radius, energy};
                    insertSorted(newCluster, clusters);
                }
            }
        }
    }
}
