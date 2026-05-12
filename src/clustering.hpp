#define ETA_SIZE 30
#define PHI_SIZE 60
#define N_CLUSTERS 8
#define MAX_RADIUS 3

void padRegions(int regions[ETA_SIZE][PHI_SIZE], int paddedRegions[ETA_SIZE + 2*MAX_RADIUS][PHI_SIZE + 2*MAX_RADIUS]) {
    // Copy regions to middle
    for (int iEta = 0; iEta < ETA_SIZE; iEta++) {
        for (int iPhi = 0; iPhi < PHI_SIZE; iPhi++) {
            paddedRegions[iEta + MAX_RADIUS][iPhi + MAX_RADIUS] = regions[iEta][iPhi];
        }
    }
    
    // Pad eta out of bounds with 0
    for (int iEta = 0; iEta < MAX_RADIUS; iEta++) {
        for (int iPhi = 0; iPhi < PHI_SIZE + 2*MAX_RADIUS; iPhi++) {
            paddedRegions[iEta][iPhi] = 0;
            paddedRegions[iEta + MAX_RADIUS + ETA_SIZE][iPhi] = 0;
        }
    }

    // Pad phi out of bounds with periodic boundary condition
    for (int iEta = 0; iEta < ETA_SIZE; iEta++) {
        for (int iPhi = 0; iPhi < MAX_RADIUS; iPhi++) {
            paddedRegions[iEta + MAX_RADIUS][iPhi] = regions[iEta][PHI_SIZE - MAX_RADIUS + iPhi];
            paddedRegions[iEta + MAX_RADIUS][MAX_RADIUS + PHI_SIZE + iPhi] = regions[iEta][iPhi];
        }
    }
}

bool isLocalMaximum(int paddedRegions[ETA_SIZE + 2*MAX_RADIUS][PHI_SIZE + 2*MAX_RADIUS], int iEta, int iPhi) {
    for (int deltaEta = -1; deltaEta <= 1; deltaEta++) {
        for (int deltaPhi = -1; deltaPhi <= 1; deltaPhi++) {
            if (
                ((deltaEta != 0) || (deltaPhi != 0)) &&
                (paddedRegions[iEta][iPhi] <= paddedRegions[iEta + deltaEta][iPhi + deltaPhi])
            ) {
                return false;
            }
        }
    }
    return true;
}

void calculateRadiusAndEnergy(int paddedRegions[ETA_SIZE + 2*MAX_RADIUS][PHI_SIZE + 2*MAX_RADIUS], int iEta, int iPhi, int* radius, int* energy) {
    // Determine size by ensuring that each ring  is less than or equal to the previous ring

    int totEnergy = paddedRegions[iEta][iPhi];
    bool valid = true;

    for (int testRad = 1; testRad <= 3; testRad++) {
        for (int deltaEta = -testRad; deltaEta <= testRad; deltaEta++) {
            int edgeEta = iEta + deltaEta;
            int topEdgePhi = iPhi + testRad;
            int botEdgePhi = iPhi - testRad;

            for (int edge = -1; edge <= 1; edge++) {
                if (
                    (paddedRegions[edgeEta][topEdgePhi] < paddedRegions[edgeEta + edge][topEdgePhi + 1]) ||
                    (paddedRegions[edgeEta][botEdgePhi] < paddedRegions[edgeEta + edge][botEdgePhi - 1])
                ) {
                    // return;
                	valid = false;
                }
            }
            if (valid) {
            	totEnergy += paddedRegions[edgeEta][topEdgePhi] + paddedRegions[edgeEta][botEdgePhi];
            }
        }

        for (int deltaPhi = -testRad; deltaPhi <= testRad; deltaPhi++) {
            int edgePhi = iPhi + deltaPhi;
            int topEdgeEta = iEta + testRad;
            int botEdgeEta = iEta - testRad;

            for (int edge = -1; edge <= 1; edge++) {
                if (
                    (paddedRegions[topEdgeEta][edgePhi] < paddedRegions[topEdgeEta + 1][edgePhi + edge]) ||
                    (paddedRegions[botEdgeEta][edgePhi] < paddedRegions[botEdgeEta - 1][edgePhi + edge])
                ) {
                    // return;
                	valid = false;
                }
            }
        }
        if (valid) {
			for (int deltaPhi = -testRad + 1; deltaPhi <= testRad - 1; deltaPhi++) {
				int edgePhi = iPhi + deltaPhi;
				int topEdgeEta = iEta + testRad;
				int botEdgeEta = iEta - testRad;
				totEnergy += paddedRegions[topEdgeEta][edgePhi] + paddedRegions[botEdgeEta][edgePhi];
			}
        }

        // If it reaches this point, then ring is valid
        if (valid) {
        	*radius = testRad;
        	*energy = totEnergy;
        }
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
