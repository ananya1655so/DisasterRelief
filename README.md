🚑 Disaster Relief Resource Allocation System

A C++ project that uses Greedy and Dynamic Programming (0/1 Knapsack) algorithms to optimally allocate limited relief resources across disaster-affected regions.


📋 Project Overview
In disaster scenarios like floods or earthquakes, resources (food, water, medicine) are limited while many regions need help simultaneously. This project solves the problem of distributing resources in the most impactful way possible.
Each region is evaluated using:
Impact = (Urgency × Population) / Distance
This ensures:

More urgent regions are prioritized
Regions with larger populations are valued higher
Farther regions are slightly deprioritized due to delivery difficulty


⚙️ Algorithms Used
🟠 Greedy Algorithm

Sorts regions by impact-per-resource-unit ratio
Picks the best region at each step until resources run out
Fast but may miss the globally optimal solution

🔵 Dynamic Programming — 0/1 Knapsack

Explores all possible combinations of regions
Builds a DP table: dp[i][w] = max impact using first i regions with w resource units
Backtracks to find the exact selected regions
Guarantees the optimal solution


📁 Project Structure
disaster-relief/
├── disaster_relief.cpp   # Main source file (Greedy + DP)
└── README.md             # Project documentation

🚀 How to Compile & Run
Requirements

C++ compiler with C++17 support (g++, clang++, etc.)

Compile
bashg++ -O2 -std=c++17 -o disaster_relief disaster_relief.cpp
Run
bash./disaster_relief
You will be prompted to choose:
[1] Use built-in demo data (10 regions)
[2] Enter custom region data

🖥️ Sample Output
==============================================================
  DISASTER RELIEF RESOURCE ALLOCATION SYSTEM
==============================================================
  Algorithms: Greedy | Dynamic Programming (0/1 Knapsack)
  Impact Formula: (Urgency x Population) / Distance
==============================================================

  ALL AFFECTED REGIONS
--------------------------------------------------------------
ID  Region           Urgency  Population  Dist(km)  Cost  Impact
--------------------------------------------------------------
1   Flood Zone A     9        5000        10.0      4     4500.00
5   Urban Ruins      10       12000       5.0       8     24000.00
...

  GREEDY Result:
    [5] Urban Ruins    (impact=24000.00, cost=8 units)
    [1] Flood Zone A   (impact=4500.00,  cost=4 units)
    [2] Coastal Shelter(impact=840.00,   cost=3 units)
  Total Impact: 29340.0000  |  Resources Used: 15/15

  DP Result:
    Same optimal selection found.
  Total Impact: 29340.0000  |  Resources Used: 15/15

🧠 Key Concepts Demonstrated
ConceptDetailsGreedyImpact/cost ratio sorting, O(n log n)Dynamic Programming0/1 Knapsack, O(n × W) time & spaceImpact MetricMulti-factor formula: urgency, population, distanceBacktrackingDP table trace-back to find selected regionsComparisonSide-by-side output of both algorithms
