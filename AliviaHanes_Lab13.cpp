#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Faulty function from the assignment
bool failllecture(const vector<int>& attendance_records) {
    int absent_count = 0;
    for (int i = 1; i < attendance_records.size(); ++i) {
        absent_count += attendance_records[i] == 0;
    }
    return absent_count >= 3;
}

// Helper to print a vector
string vecToString(const vector<int>& v) {
    string s = "[";
    for (int i = 0; i < v.size(); i++) {
        s += to_string(v[i]);
        if (i < v.size() - 1) s += ", ";
    }
    s += "]";
    return s;
}

// Run and print one test case
void runTest(
    const string& label,
    const vector<int>& attendance,
    bool expected)
{
    bool actual = failllecture(attendance);
    cout << "=== " << label << " ===\n";
    cout << "Attendance: " << vecToString(attendance) << "\n";
    cout << "Expected Output: " << (expected ? "true" : "false") << "\n";
    cout << "Actual Output:   " << (actual   ? "true" : "false") << "\n";
    cout << "Result: " << ((actual == expected) ? "PASS" : "FAIL") << "\n\n";
}

int main() {

    cout << "======================================\n";
    cout << "QUESTION 1: Locate and Explain the Fault\n";
    cout << "======================================\n";
    cout << "Fault: The loop starts at index 1, so it skips the first lecture.\n";
    cout << "Code: for (int i = 1; i < attendance_records.size(); ++i)\n";
    cout << "Impact: If the student is absent in lecture 0, it is not counted.\n\n";

    cout << "======================================\n";
    cout << "QUESTION 2: Test Case That Does NOT Execute the Fault\n";
    cout << "======================================\n";
    cout << "Impossible. Any valid attendance record has 10 entries, and the loop\n";
    cout << "always starts at index 1, so the fault is always executed.\n\n";

    cout << "======================================\n";
    cout << "QUESTION 3: Executes the Fault but No Error State\n";
    cout << "======================================\n";

    vector<int> q3 = {1,1,1,1,1,1,1,1,1,1}; // All present
    runTest("Q3 Test Case", q3, false);

    cout << "Explanation: Skipping index 0 does not change anything because it is 1.\n\n";

    cout << "======================================\n";
    cout << "QUESTION 4: Error State but No Failure\n";
    cout << "======================================\n";

    vector<int> q4 = {0,0,1,1,1,1,1,1,1,1};
    // True number of absences = 2 → student should NOT fail
    runTest("Q4 Test Case", q4, false);

    cout << "Explanation: Program miscounts absences (1 instead of 2) but final\n";
    cout << "output is still correct (student should not fail).\n\n";

    cout << "======================================\n";
    cout << "QUESTION 5: Failure\n";
    cout << "======================================\n";

    vector<int> q5 = {0,0,0,1,1,1,1,1,1,1};
    // True number of absences = 3 → student SHOULD fail
    runTest("Q5 Test Case", q5, true);

    cout << "Explanation: Program incorrectly counts only 2 absences, so it outputs false.\n";
    cout << "This is a failure because the visible behavior is incorrect.\n\n";

    return 0;
}
