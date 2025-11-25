/*
------------------------------------------------------------
lab13 – Fault, Error, Failure Analysis
Student: Alivia Hanes
Date: 11/25/2025
------------------------------------------------------------

***********************
*** Written Answers ***
***********************

1. Is there a fault in the program? If so, locate it and explain.

Yes. The fault is in the loop:

    for (int i = 1; i < attendance_records.size(); ++i)

It skips index 0, meaning the first lecture is never counted. This can cause incorrect absence totals.

-----------------------------------------------------------------------

2. Test case that does NOT execute the fault.

Test Case: {1,1,1,1,1,1,1,1,1,1}
Expected (correct): false
Actual (faulty):    false

Reason: Index 0 is present (1), so ignoring it does not affect the logic.

-----------------------------------------------------------------------

3. Test case that executes the fault but does NOT cause an error state.

Test Case: {0,0,0,0,1,1,1,1,1,1}
Correct output: true
Faulty output:  true

Reason: Fault is executed (index 0 is ignored), but both still produce the same final result.

-----------------------------------------------------------------------

4. Test case that results in an error state but NOT a failure.

Test Case: {0,1,1,1,1,1,1,1,1,1}
Correct output: false
Faulty output:  false

Reason: Internal absence count differs, but the final decision is still correct.

-----------------------------------------------------------------------

5. Test case that results in a failure.

Test Case: {0,0,0,1,1,1,1,1,1,1}
Correct output: true
Faulty output:  false

Reason: Fault causes incorrect final return value → FAILURE.

------------------------------------------------------------
*/

#include <iostream>
#include <vector>
using namespace std;

// ---------------------------------------------------
// Original faulty function
// ---------------------------------------------------
bool faillecture_faulty(const vector<int>& attendance_records) {
    int absent_count = 0;

    // FAULT: Loop starts at 1 (skips lecture 0)
    for (size_t i = 1; i < attendance_records.size(); ++i) {
        absent_count += (attendance_records[i] == 0);
    }

    return absent_count >= 3;
}

// ---------------------------------------------------
// Corrected function
// ---------------------------------------------------
bool faillecture_correct(const vector<int>& attendance_records) {
    int absent_count = 0;

    // FIX: Start at index 0
    for (size_t i = 0; i < attendance_records.size(); ++i) {
        absent_count += (attendance_records[i] == 0);
    }

    return absent_count >= 3;
}

// Utility function to run a test case
void runTest(const vector<int>& test, const string& label) {
    bool faulty = faillecture_faulty(test);
    bool correct = faillecture_correct(test);

    cout << "-----------------------------\n";
    cout << label << "\n";
    cout << "Attendance: { ";
    for (int v : test) cout << v << " ";
    cout << "}\n";
    cout << "Faulty output:  " << (faulty ? "FAIL" : "PASS") << "\n";
    cout << "Correct output: " << (correct ? "FAIL" : "PASS") << "\n";
}

int main() {

    // Test Case 1 — does NOT execute fault
    vector<int> tc1 = {1,1,1,1,1,1,1,1,1,1};

    // Test Case 2 — executes fault, no error state
    vector<int> tc2 = {0,0,0,0,1,1,1,1,1,1};

    // Test Case 3 — error state but not failure
    vector<int> tc3 = {0,1,1,1,1,1,1,1,1,1};

    // Test Case 4 — failure
    vector<int> tc4 = {0,0,0,1,1,1,1,1,1,1};

    cout << "\nRUNNING ALL TEST CASES\n";
    runTest(tc1, "Test Case 1: Fault NOT executed");
    runTest(tc2, "Test Case 2: Fault executed, no error state");
    runTest(tc3, "Test Case 3: Error state, no failure");
    runTest(tc4, "Test Case 4: FAILURE case");

    return 0;
}
