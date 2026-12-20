#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <limits>

using namespace std;

const int MAX = 25;

// Structure for Activity
struct Activity {
    int id;
    string name;
    int start;
    int finish;
};

// High-resolution timer in microseconds (cross-platform C++ chrono)
double getHighResTimeMicroseconds() {
    auto now = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::nanoseconds>(now.time_since_epoch());
    return duration.count() / 1000.0;
}

// Merge function for Merge Sort (sorts by finish time)
void merge(Activity arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Activity L[MAX], R[MAX];

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (L[i].finish <= R[j].finish)
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1)
        arr[k++] = L[i++];
    while (j < n2)
        arr[k++] = R[j++];
}

// Merge Sort: O(n log n)
void mergeSort(Activity arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// Greedy Algorithm: O(n log n)
int greedySelection(Activity arr[], int n, Activity selected[]) {
    if (n == 0) return 0;

    Activity temp[MAX];
    for (int i = 0; i < n; i++)
        temp[i] = arr[i];

    mergeSort(temp, 0, n - 1);

    int count = 0;
    selected[count++] = temp[0];
    int lastFinish = temp[0].finish;

    for (int i = 1; i < n; i++) {
        if (temp[i].start >= lastFinish) {
            selected[count++] = temp[i];
            lastFinish = temp[i].finish;
        }
    }
    return count;
}

// Check whether two activities overlap
bool isCompatible(const Activity& a, const Activity& b) {
    return (a.finish <= b.start || b.finish <= a.start);
}

// Check whether a subset is valid
bool isValidSubset(Activity arr[], int n, unsigned int mask) {
    for (int i = 0; i < n; i++) {
        if (!(mask & (1U << i))) continue;
        for (int j = i + 1; j < n; j++) {
            if (!(mask & (1U << j))) continue;
            if (!isCompatible(arr[i], arr[j])) return false;
        }
    }
    return true;
}

// Brute Force Algorithm: O(n^2 * 2^n)
int bruteForceSelection(Activity arr[], int n, Activity selected[]) {
    int bestCount = 0;
    unsigned int total = 1U << n;

    for (unsigned int mask = 0; mask < total; mask++) {
        int count = 0;
        for (int i = 0; i < n; i++) {
            if (mask & (1U << i)) count++;
        }

        if (count <= bestCount) continue;

        if (isValidSubset(arr, n, mask)) {
            bestCount = count;
            int k = 0;
            for (int i = 0; i < n; i++) {
                if (mask & (1U << i))
                    selected[k++] = arr[i];
            }
        }
    }
    // Sort selected result by finish time for clean display
    mergeSort(selected, 0, bestCount - 1);
    return bestCount;
}

// Display tabular list of activities
void displayActivities(Activity list[], int count, const string& title) {
    cout << "\n========== " << title << " ==========\n";
    if (count == 0) {
        cout << "No activities available.\n";
        return;
    }
    cout << left << setw(6) << "ID"
         << setw(18) << "Task Name"
         << setw(8) << "Start"
         << setw(8) << "Finish"
         << setw(8) << "Duration" << "\n";
    cout << "----------------------------------------------------\n";
    for (int i = 0; i < count; i++) {
        string idStr = "A" + to_string(list[i].id);
        cout << left << setw(6) << idStr
             << setw(18) << list[i].name
             << setw(8) << list[i].start
             << setw(8) << list[i].finish
             << setw(8) << (list[i].finish - list[i].start) << "\n";
    }
    cout << "----------------------------------------------------\n";
    cout << "Total Count: " << count << "\n";
}

// Visual ASCII Gantt Chart for Selected Schedule
void displayGanttChart(Activity selected[], int count) {
    if (count == 0) {
        cout << "\nRun the scheduler first to view the timeline!\n";
        return;
    }

    int maxTime = 0;
    for (int i = 0; i < count; i++) {
        if (selected[i].finish > maxTime)
            maxTime = selected[i].finish;
    }

    if (maxTime > 50) {
        cout << "\n[Timeline scaled down: Max finish time " << maxTime << " exceeds 50 units]\n";
        return;
    }

    cout << "\n========== OPTIMAL SCHEDULE TIMELINE ==========\n";
    for (int i = 0; i < count; i++) {
        cout << "A" << left << setw(2) << selected[i].id << " |";
        for (int t = 0; t < maxTime; t++) {
            if (t >= selected[i].start && t < selected[i].finish)
                cout << "#";
            else
                cout << ".";
        }
        cout << "| [" << selected[i].start << " - " << selected[i].finish
             << "] (" << selected[i].name << ")\n";
    }
    cout << "    +";
    for (int t = 0; t < maxTime; t++) cout << "-";
    cout << "+\n";
}

// Generate random test cases for benchmarking
int generateRandomActivities(Activity arr[]) {
    int count;
    cout << "Enter number of random activities to generate (1-" << MAX << "): ";
    cin >> count;

    if (count < 1 || count > MAX) {
        cout << "Invalid count! Must be between 1 and " << MAX << ".\n";
        return 0;
    }

    const string sampleNames[] = {
        "Code Review", "Team Sync", "DB Migration", "UI Design",
        "API Testing", "Client Call", "Bug Triage", "Sprint Plan",
        "Doc Update", "Security Audit"
    };

    srand(static_cast<unsigned int>(time(nullptr)));
    for (int i = 0; i < count; i++) {
        arr[i].id = i + 1;
        arr[i].name = sampleNames[i % 10];
        arr[i].start = rand() % 20;                        // Start between 0 and 19
        arr[i].finish = arr[i].start + (rand() % 8) + 1;   // Duration 1 to 8
    }
    cout << "Successfully generated " << count << " random activities!\n";
    return count;
}

// Export comparison report to a text file
void exportReport(Activity all[], int n, Activity greedy[], int gCount, double gTime, double bTime) {
    ofstream fp("schedule_report.txt");
    if (!fp.is_open()) {
        cout << "Error creating report file!\n";
        return;
    }

    fp << "====================================================\n";
    fp << "      CSE 246 - ACTIVITY SELECTION REPORT           \n";
    fp << "====================================================\n\n";
    fp << "Total Input Activities : " << n << "\n";
    fp << "Optimal Tasks Selected : " << gCount << "\n";
    fp << fixed << setprecision(3);
    fp << "Greedy Execution Time  : " << gTime << " microseconds\n";
    fp << "Brute Force Time       : " << bTime << " microseconds\n\n";

    fp << "Optimal Schedule:\n";
    fp << left << setw(6) << "ID"
       << setw(18) << "Task Name"
       << setw(8) << "Start"
       << setw(8) << "Finish" << "\n";
    fp << "--------------------------------------------\n";
    for (int i = 0; i < gCount; i++) {
        string idStr = "A" + to_string(greedy[i].id);
        fp << left << setw(6) << idStr
           << setw(18) << greedy[i].name
           << setw(8) << greedy[i].start
           << setw(8) << greedy[i].finish << "\n";
    }

    fp.close();
    cout << "\nReport successfully exported to 'schedule_report.txt'!\n";
}

int main() {
    Activity activities[MAX];
    Activity greedyResult[MAX];
    Activity bruteResult[MAX];

    int n = 0, greedyCount = 0, bruteCount = 0;
    double greedyTime = 0.0, bruteTime = 0.0;
    bool hasRun = false;
    int choice;

    while (true) {
        cout << "\n============================================\n";
        cout << "     TASK SCHEDULER & ALGORITHM ANALYZER    \n";
        cout << "============================================\n";
        cout << "1. Enter Activities Manually\n";
        cout << "2. Generate Random Dataset (For Benchmarking)\n";
        cout << "3. Add a Single Activity\n";
        cout << "4. View All Activities\n";
        cout << "5. Run Greedy vs. Brute Force Comparison\n";
        cout << "6. View Visual Gantt Timeline\n";
        cout << "7. Export Results to File\n";
        cout << "0. Exit\n";
        cout << "--------------------------------------------\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1: {
                cout << "\nEnter number of activities (1-" << MAX << "): ";
                cin >> n;
                if (n < 1 || n > MAX) {
                    cout << "Invalid number! Must be 1-" << MAX << ".\n";
                    n = 0;
                    break;
                }
                for (int i = 0; i < n; i++) {
                    activities[i].id = i + 1;
                    cout << "\n--- Activity A" << i + 1 << " ---\n";
                    cout << "Task Name (no spaces, e.g., Lecture): ";
                    cin >> activities[i].name;
                    cout << "Start Time: ";
                    cin >> activities[i].start;
                    cout << "Finish Time: ";
                    cin >> activities[i].finish;

                    if (activities[i].start < 0 || activities[i].start >= activities[i].finish) {
                        cout << "Invalid times! Start must be >= 0 and Finish > Start. Re-enter.\n";
                        i--;
                    }
                }
                hasRun = false;
                break;
            }

            case 2:
                n = generateRandomActivities(activities);
                hasRun = false;
                break;

            case 3: {
                if (n >= MAX) {
                    cout << "Maximum limit (" << MAX << ") reached!\n";
                    break;
                }
                activities[n].id = n + 1;
                cout << "Task Name (no spaces): ";
                cin >> activities[n].name;
                cout << "Start Time: ";
                cin >> activities[n].start;
                cout << "Finish Time: ";
                cin >> activities[n].finish;

                if (activities[n].start < 0 || activities[n].start >= activities[n].finish) {
                    cout << "Invalid time interval! Activity not added.\n";
                } else {
                    n++;
                    hasRun = false;
                    cout << "Activity A" << n << " added successfully!\n";
                }
                break;
            }

            case 4:
                displayActivities(activities, n, "ALL REGISTERED ACTIVITIES");
                break;

            case 5: {
                if (n == 0) {
                    cout << "\nPlease enter or generate activities first!\n";
                    break;
                }

                // Greedy Execution
                double t1 = getHighResTimeMicroseconds();
                greedyCount = greedySelection(activities, n, greedyResult);
                double t2 = getHighResTimeMicroseconds();
                greedyTime = t2 - t1;

                // Brute Force Execution
                if (n > 22) {
                    cout << "\n[Notice: Running Brute Force on N=" << n << " (2^" << n << " combinations) may take a few seconds...]\n";
                }
                t1 = getHighResTimeMicroseconds();
                bruteCount = bruteForceSelection(activities, n, bruteResult);
                t2 = getHighResTimeMicroseconds();
                bruteTime = t2 - t1;

                displayActivities(greedyResult, greedyCount, "GREEDY OPTIMAL SCHEDULE");
                displayActivities(bruteResult, bruteCount, "BRUTE FORCE OPTIMAL SCHEDULE");

                cout << "\n========== EMPIRICAL PERFORMANCE ==========\n";
                cout << left << setw(15) << "Algorithm"
                     << setw(17) << "Complexity"
                     << setw(11) << "Selected"
                     << "Time (us)\n";
                cout << "----------------------------------------------------\n";
                cout << fixed << setprecision(3);
                cout << left << setw(15) << "Greedy"
                     << setw(17) << "O(n log n)"
                     << setw(11) << greedyCount
                     << greedyTime << " us\n";
                cout << left << setw(15) << "Brute Force"
                     << setw(17) << "O(n^2 * 2^n)"
                     << setw(11) << bruteCount
                     << bruteTime << " us\n";
                cout << "----------------------------------------------------\n";

                if (greedyCount == bruteCount) {
                    cout << "Verification: PASSED (Both found optimal size = " << greedyCount << ")\n";
                    if (greedyTime > 0) {
                        cout << fixed << setprecision(2);
                        cout << "Speedup     : Greedy is " << (bruteTime / greedyTime) << "x faster than Brute Force\n";
                    }
                }
                hasRun = true;
                break;
            }

            case 6:
                if (!hasRun) {
                    cout << "\nPlease run Option 5 first to generate the optimal schedule!\n";
                } else {
                    displayGanttChart(greedyResult, greedyCount);
                }
                break;

            case 7:
                if (!hasRun) {
                    cout << "\nPlease run Option 5 first before exporting!\n";
                } else {
                    exportReport(activities, n, greedyResult, greedyCount, greedyTime, bruteTime);
                }
                break;

            case 0:
                cout << "\nExiting Task Scheduler. Good luck with your project!\n";
                return 0;

            default:
                cout << "\nInvalid choice! Please select 0-7.\n";
        }
    }
}