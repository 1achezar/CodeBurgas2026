#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iomanip>

using namespace std;

struct Obj
{
    double x;
    double y;
    int t_create;
    bool deleted;
};

const int G = 50;

int getCellIndex(double val)
{
    int idx = static_cast<int>((val + 1.0) / 2.0 * G);
    if (idx < 0) idx = 0;
    if (idx >= G) idx = G - 1;
    return idx;
}

void processCell(int r, int c, int level, double qx, double qy, int qt,
                 double bestDists[], int &bestCount, int K,
                 const vector<int> grid[6][G][G], const vector<Obj>& allObjects)
{

    const auto&cellList = grid[level][r][c];
    int count = cellList.size();

    for (int i = 0; i < count; i++)
    {
        int objId = cellList[i];
        const Obj&obj = allObjects[objId];

        if (obj.deleted || obj.t_create > qt) continue;

        double dx = obj.x - qx;
        double dy = obj.y - qy;
        double d2 = dx * dx + dy * dy;
        double dist = d2 * (1.0 + (qt - obj.t_create));

        if (bestCount < K)
        {
            int idx = bestCount - 1;
            while (idx >= 0 && bestDists[idx] > dist)
            {
                bestDists[idx + 1] = bestDists[idx];
                idx--;
            }
            bestDists[idx + 1] = dist;
            bestCount++;
        }
        else
        {
            if (dist >= bestDists[K - 1]) continue;
            int idx = K - 2;
            while (idx >= 0 && bestDists[idx] > dist)
            {
                bestDists[idx + 1] = bestDists[idx];
                idx--;
            }
            bestDists[idx + 1] = dist;
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int Q;
    if (!(cin >> Q)) return 0;

    static vector<int> grid[6][G][G] ;
    vector<Obj> allObjects;
    allObjects.reserve(Q);

    double totalSum = 0;

    for (int i = 0; i < Q; i++)
    {
        string command;
        cin >> command;

        if (command == "ADD")
        {
            double x, y;
            int level, t;
            cin >> x >> y >> level >> t;

            allObjects.push_back({ x, y, t, false});
    int objId = allObjects.size() - 1;

    int c = getCellIndex(x);
    int r = getCellIndex(y);
    grid[level][r][c].push_back(objId);
} 
        else if (command == "DEL") {
            int id;
cin >> id;
            if (id >= 1 && id <= (int) allObjects.size()) {
                allObjects[id - 1].deleted = true;
            }
        } 
        else if (command == "QUERY")
{
    double qx, qy;
    int level, K, qt;
    cin >> qx >> qy >> level >> K >> qt;

    int qc = getCellIndex(qx);
    int qr = getCellIndex(qy);

    double bestDists[10];
    int bestCount = 0;

    for (int radius = 0; radius <= G; radius++)
    {
        bool anyInBounds = false;

        if (radius == 0)
        {
            anyInBounds = true;
            processCell(qr, qc, level, qx, qy, qt, bestDists, bestCount, K, grid, allObjects);
        }
        else
        {
            int rTop = qr + radius;
            int rBot = qr - radius;
            int cLeft = qc - radius;
            int cRight = qc + radius;

            if (rTop >= 0 && rTop < G)
            {
                int cMin = max(0, cLeft);
                int cMax = min(G - 1, cRight);
                for (int col = cMin; col <= cMax; col++)
                {
                    anyInBounds = true;
                    processCell(rTop, col, level, qx, qy, qt, bestDists, bestCount, K, grid, allObjects);
                }
            }
            if (rBot >= 0 && rBot < G)
            {
                int cMin = max(0, cLeft);
                int cMax = min(G - 1, cRight);
                for (int col = cMin; col <= cMax; col++)
                {
                    anyInBounds = true;
                    processCell(rBot, col, level, qx, qy, qt, bestDists, bestCount, K, grid, allObjects);
                }
            }
            if (cLeft >= 0 && cLeft < G)
            {
                int rMin = max(0, rBot + 1);
                int rMax = min(G - 1, rTop - 1);
                for (int row = rMin; row <= rMax; row++)
                {
                    anyInBounds = true;
                    processCell(row, cLeft, level, qx, qy, qt, bestDists, bestCount, K, grid, allObjects);
                }
            }
            if (cRight >= 0 && cRight < G)
            {
                int rMin = max(0, rBot + 1);
                int rMax = min(G - 1, rTop - 1);
                for (int row = rMin; row <= rMax; row++)
                {
                    anyInBounds = true;
                    processCell(row, cRight, level, qx, qy, qt, bestDists, bestCount, K, grid, allObjects);
                }
            }
        }

        if (!anyInBounds) break;

        if (bestCount == K)
        {
            double maxDistInHeap = bestDists[K - 1];

            double leftBoundDist = (qc - radius > 0) ? (qx - (-1.0 + (double)(qc - radius) * 2.0 / G)) : 1e9;
            double rightBoundDist = (qc + radius < G - 1) ? ((-1.0 + (double)(qc + radius + 1) * 2.0 / G) - qx) : 1e9;
            double botBoundDist = (qr - radius > 0) ? (qy - (-1.0 + (double)(qr - radius) * 2.0 / G)) : 1e9;
            double topBoundDist = (qr + radius < G - 1) ? ((-1.0 + (double)(qr + radius + 1) * 2.0 / G) - qy) : 1e9;

            double minDx = min(leftBoundDist, rightBoundDist);
            double minDy = min(botBoundDist, topBoundDist);
            double minEdgeDist = min(minDx, minDy);

            if (minEdgeDist >= 0)
            {
                double minSD = minEdgeDist * minEdgeDist;
                if (minSD >= maxDistInHeap) break;
            }
        }
    }

    for (int b = 0; b < bestCount; b++)
    {
        totalSum += bestDists[b];
    }
}
    }

    cout << fixed << setprecision(4) << totalSum << "\n";

return 0;
}