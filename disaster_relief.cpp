/*
 * ============================================================
 *  DISASTER RELIEF RESOURCE ALLOCATION SYSTEM
 *  Algorithms: Greedy + Dynamic Programming (0/1 Knapsack)
 *  Impact Formula: (Urgency x Population) / Distance
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <string>
#include <cmath>
#include <limits>

using namespace std;

// ─────────────────────────────────────────────
//  DATA STRUCTURES
// ─────────────────────────────────────────────

struct Region {
    int    id;
    string name;
    int    urgency;      // 1–10 scale
    int    population;   // number of people
    double distance;     // km from supply center
    int    resourceCost; // units of resource needed
    double impact;       // computed: (urgency * population) / distance
};

struct AllocationResult {
    vector<int> selectedRegions; // indices into region list
    double      totalImpact;
    int         resourcesUsed;
};

// ─────────────────────────────────────────────
//  UTILITY
// ─────────────────────────────────────────────

void printSeparator(char c = '-', int width = 62) {
    cout << string(width, c) << "\n";
}

void printHeader(const string& title) {
    printSeparator('=');
    cout << "  " << title << "\n";
    printSeparator('=');
}

void printRegionTable(const vector<Region>& regions) {
    printSeparator();
    cout << left
         << setw(4)  << "ID"
         << setw(16) << "Region"
         << setw(10) << "Urgency"
         << setw(12) << "Population"
         << setw(11) << "Dist(km)"
         << setw(10) << "Cost"
         << setw(10) << "Impact"
         << "\n";
    printSeparator();
    for (const auto& r : regions) {
        cout << left
             << setw(4)  << r.id
             << setw(16) << r.name
             << setw(10) << r.urgency
             << setw(12) << r.population
             << setw(11) << fixed << setprecision(1) << r.distance
             << setw(10) << r.resourceCost
             << setw(10) << fixed << setprecision(2) << r.impact
             << "\n";
    }
    printSeparator();
}

void printResult(const AllocationResult& result,
                 const vector<Region>&   regions,
                 const string&           algorithmName,
                 int                     totalResources)
{
    cout << "\n>>> " << algorithmName << " Result:\n";
    printSeparator('-', 50);
    cout << "  Selected Regions:\n";
    for (int idx : result.selectedRegions) {
        const Region& r = regions[idx];
        cout << "    [" << r.id << "] " << r.name
             << "  (impact=" << fixed << setprecision(2) << r.impact
             << ", cost=" << r.resourceCost << " units)\n";
    }
    printSeparator('-', 50);
    cout << "  Total Impact     : " << fixed << setprecision(4) << result.totalImpact << "\n";
    cout << "  Resources Used   : " << result.resourcesUsed
         << " / " << totalResources << " units\n";
    cout << "  Regions Helped   : " << result.selectedRegions.size() << "\n";
    printSeparator('-', 50);
}

// ─────────────────────────────────────────────
//  IMPACT CALCULATION
// ─────────────────────────────────────────────

double computeImpact(const Region& r) {
    if (r.distance <= 0) return 0;
    return (static_cast<double>(r.urgency) * r.population) / r.distance;
}

// ─────────────────────────────────────────────
//  ALGORITHM 1 — GREEDY
//  Sort by impact-per-cost ratio, pick greedily
// ─────────────────────────────────────────────

AllocationResult greedyAllocation(vector<Region> regions, int totalResources) {
    // Sort by impact / resourceCost descending (best bang per unit)
    vector<int> indices(regions.size());
    for (int i = 0; i < (int)regions.size(); i++) indices[i] = i;

    sort(indices.begin(), indices.end(), [&](int a, int b) {
        double ratioA = regions[a].impact / regions[a].resourceCost;
        double ratioB = regions[b].impact / regions[b].resourceCost;
        return ratioA > ratioB;
    });

    AllocationResult result;
    result.totalImpact   = 0.0;
    result.resourcesUsed = 0;

    int remaining = totalResources;
    for (int idx : indices) {
        if (regions[idx].resourceCost <= remaining) {
            result.selectedRegions.push_back(idx);
            result.totalImpact   += regions[idx].impact;
            result.resourcesUsed += regions[idx].resourceCost;
            remaining            -= regions[idx].resourceCost;
        }
    }
    return result;
}

// ─────────────────────────────────────────────
//  ALGORITHM 2 — DYNAMIC PROGRAMMING (0/1 Knapsack)
//  Maximise total impact subject to resource budget
//  Impact is scaled to integer for DP table
// ─────────────────────────────────────────────

AllocationResult dpAllocation(const vector<Region>& regions, int totalResources) {
    int n = regions.size();

    // Scale factor: multiply impact by 100 and round to preserve 2 decimal places
    const int SCALE = 100;
    vector<int> impactScaled(n);
    for (int i = 0; i < n; i++) {
        impactScaled[i] = static_cast<int>(round(regions[i].impact * SCALE));
    }

    // DP table: dp[i][w] = max scaled impact using first i items with w resources
    // Use 1D rolling array to save memory
    vector<vector<int>> dp(n + 1, vector<int>(totalResources + 1, 0));

    for (int i = 1; i <= n; i++) {
        int cost   = regions[i - 1].resourceCost;
        int val    = impactScaled[i - 1];
        for (int w = 0; w <= totalResources; w++) {
            dp[i][w] = dp[i - 1][w]; // don't take region i
            if (w >= cost) {
                dp[i][w] = max(dp[i][w], dp[i - 1][w - cost] + val);
            }
        }
    }

    // Backtrack to find which regions were selected
    AllocationResult result;
    result.totalImpact   = 0.0;
    result.resourcesUsed = 0;

    int w = totalResources;
    for (int i = n; i >= 1; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            int idx = i - 1;
            result.selectedRegions.push_back(idx);
            result.totalImpact   += regions[idx].impact;
            result.resourcesUsed += regions[idx].resourceCost;
            w -= regions[idx].resourceCost;
        }
    }
    // Reverse so IDs appear in ascending order
    reverse(result.selectedRegions.begin(), result.selectedRegions.end());
    return result;
}

// ─────────────────────────────────────────────
//  COMPARISON SUMMARY
// ─────────────────────────────────────────────

void printComparison(const AllocationResult& greedy,
                     const AllocationResult& dp,
                     int totalResources)
{
    printHeader("ALGORITHM COMPARISON");
    cout << left
         << setw(26) << "Metric"
         << setw(18) << "Greedy"
         << setw(18) << "DP (Optimal)"
         << "\n";
    printSeparator();

    cout << left
         << setw(26) << "Total Impact"
         << setw(18) << fixed << setprecision(4) << greedy.totalImpact
         << setw(18) << fixed << setprecision(4) << dp.totalImpact
         << "\n";

    cout << left
         << setw(26) << "Resources Used"
         << setw(18) << (to_string(greedy.resourcesUsed) + "/" + to_string(totalResources))
         << setw(18) << (to_string(dp.resourcesUsed)     + "/" + to_string(totalResources))
         << "\n";

    cout << left
         << setw(26) << "Regions Helped"
         << setw(18) << greedy.selectedRegions.size()
         << setw(18) << dp.selectedRegions.size()
         << "\n";

    double diff = dp.totalImpact - greedy.totalImpact;
    double pct  = (greedy.totalImpact > 0)
                  ? (diff / greedy.totalImpact) * 100.0
                  : 0.0;
    cout << left
         << setw(26) << "DP Gain over Greedy"
         << setw(18) << ""
         << fixed << setprecision(2) << "+" << pct << "%"
         << "\n";

    printSeparator();
    if (diff > 1e-9)
        cout << "  DP found a BETTER solution than Greedy by "
             << fixed << setprecision(4) << diff << " impact units.\n";
    else
        cout << "  Both algorithms found equally optimal solutions!\n";
    printSeparator('=');
}

// ─────────────────────────────────────────────
//  INPUT / DEMO DATA
// ─────────────────────────────────────────────

vector<Region> buildDemoRegions() {
    // Format: {id, name, urgency(1-10), population, distance(km), resourceCost}
    vector<Region> regions = {
        {1,  "Flood Zone A",    9, 5000,  10.0, 4},
        {2,  "Coastal Shelter", 7, 3000,  25.0, 3},
        {3,  "Mountain Camp",   5, 800,   60.0, 2},
        {4,  "River Delta",     8, 4500,  15.0, 5},
        {5,  "Urban Ruins",     10, 12000, 5.0, 8},
        {6,  "Forest Village",  4, 600,   80.0, 1},
        {7,  "Eastern Plains",  6, 2200,  30.0, 3},
        {8,  "Harbor District", 8, 3800,  20.0, 4},
        {9,  "Northern Hills",  3, 400,   100.0,1},
        {10, "Suburban Area",   7, 7000,  12.0, 6},
    };
    for (auto& r : regions) r.impact = computeImpact(r);
    return regions;
}

// Interactive mode: user enters their own regions
vector<Region> getUserRegions() {
    int n;
    cout << "Enter number of regions: ";
    cin >> n;
    vector<Region> regions(n);
    for (int i = 0; i < n; i++) {
        regions[i].id = i + 1;
        cout << "\n--- Region " << i + 1 << " ---\n";
        cout << "  Name          : "; cin >> regions[i].name;
        cout << "  Urgency (1-10): "; cin >> regions[i].urgency;
        cout << "  Population    : "; cin >> regions[i].population;
        cout << "  Distance (km) : "; cin >> regions[i].distance;
        cout << "  Resource Cost : "; cin >> regions[i].resourceCost;
        regions[i].impact = computeImpact(regions[i]);
    }
    return regions;
}

// ─────────────────────────────────────────────
//  MAIN
// ─────────────────────────────────────────────

int main() {
    printHeader("DISASTER RELIEF RESOURCE ALLOCATION SYSTEM");
    cout << "  Algorithms: Greedy | Dynamic Programming (0/1 Knapsack)\n";
    cout << "  Impact Formula: (Urgency x Population) / Distance\n";
    printSeparator('=');

    // ── Choose data source ──
    cout << "\n  [1] Use built-in demo data (10 regions)\n";
    cout << "  [2] Enter custom region data\n";
    cout << "  Choice: ";
    int choice;
    cin >> choice;

    vector<Region> regions;
    int totalResources;

    if (choice == 2) {
        regions = getUserRegions();
        cout << "\nTotal resource units available: ";
        cin >> totalResources;
    } else {
        regions        = buildDemoRegions();
        totalResources = 15; // default budget
        cout << "\n  [Using demo data with " << totalResources << " resource units]\n";
    }

    // ── Display all regions ──
    cout << "\n";
    printHeader("ALL AFFECTED REGIONS");
    printRegionTable(regions);

    // ── Run algorithms ──
    cout << "\n";
    printHeader("RUNNING ALGORITHMS");

    cout << "\n[1/2] Running Greedy Algorithm...\n";
    AllocationResult greedy = greedyAllocation(regions, totalResources);
    printResult(greedy, regions, "GREEDY", totalResources);

    cout << "\n[2/2] Running Dynamic Programming (0/1 Knapsack)...\n";
    AllocationResult dp = dpAllocation(regions, totalResources);
    printResult(dp, regions, "DYNAMIC PROGRAMMING", totalResources);

    // ── Side-by-side comparison ──
    cout << "\n";
    printComparison(greedy, dp, totalResources);

    cout << "\n  Project: Disaster Relief Resource Allocation\n";
    cout << "  GitHub : Submit to CCC as per announcement\n";
    cout << "  Deadline: 30th April\n";
    printSeparator('=');
    cout << "\n";

    return 0;
}
