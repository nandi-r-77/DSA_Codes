#include "Array.h"
#include <vector>
#include <map>
#include <unordered_map>

using namespace std;

void Array::Create() {
    int len;
    cout << "Enter the size of length" << endl;
    cin >> len;
    if (len > size || len <= 0) {
        cerr << "Length of an array is invalid" << endl;
        return;
    }
    this->length = len;
    cout << "Enter elements"<< endl;
    for (int i = 0; i < length; i++) {
        cout << "Enter element at index " << i << " : ";
        cin >> A[i];
    }
    cout << endl;
    cout << "Entered Array" << endl;
    Display();
}

void Array::Display() const {
    for (int i = 0; i < length; i++) {
        cout << A[i] << " ";
    }
    cout << endl;
}

int Array::GetElement(int index) const {
    if (index < 0 || index >= length) {
        cerr << "Invalid index" << endl;
        return -1;
    }
    return A[index];
}

void Array::SetElement(int value, int index) {
    if (index < 0 || index >= length) {
        cerr << "Invalid index" << endl;
        return;
    }
    A[index] = value;
}

int Array::GetLength() const {
    return this->length;
}

void Array::Swap(int* A, int* B) {
    int temp = *A;
    *A = *B;
    *B = temp;
}

// Check for length
bool Array::Append(int value) {
    if (length >= size) {
        cerr << "Cannot append element, Array size exceeds " << endl;
        return false;
    }
    cout << "Appending element " << value << " at last index " << length << endl;
    A[length++] = value;
    return true;
}

// Check for index value between 0 to length
// Reject if length already equal to size, cannot insert element will cause overflow
bool Array::Insert(int value, int index) {
    if (length >= size) {
        cerr << "Cannot insert element, Array size exceeds" << endl;
        return false;
    }
    if (index < 0 || index >= length) {
        cerr << "Cannot insert element, Index value is invalid" << endl;
        return false;
    }
    cout << "Inserting element " << value << " at index " << index << endl;
    for (int i = length; i > index; i--) {
        A[i] = A[i-1];
    }
    A[index] = value;
    length++;
    return true;
}

bool Array::Insert(int value) {
    if (!isSorted()) {
        cerr << "Array is not sorted " << endl;
        return false;
    }
    if (length >= size) {
        cerr << "Cannot insert element, Array size exceeds" << endl;
        return false;
    }
    int i = length - 1;
    while (i >= 0 && A[i] > value) {
        A[i + 1] = A[i];
        i--;
    }
    A[i+1] = value;
    length++;
    return true;
}

// Check for index value
bool Array::Delete(int index) {
    if (index < 0 || index >= length) {
        cerr << "Cannot delete element, Index value is invalid" << endl;
        return false;
    }
    cout << "Deleting element at index " << index << endl;
    for (int i = index; i < length -1 ; i++) {
        A[i] = A[i + 1];
    }
    length--;
    return true;
}

int Array::Sum() const {
    int sum = 0;
    for (int i = 0; i < length; i++)
        sum += A[i];
    return sum;
}

double Array::Avg() const {
    int totalSum = Sum();
    return (double)totalSum / length;
}

int Array::Min() const {
    int min = A[0];
    for (int i = 1; i < length; i++) {
        if (min > A[i]) {
            min = A[i];
        }
    }
    return min;
}

int Array::Max() const {
    int max = A[0];
    for (int i = 1; i < length; i++) {
        if (max < A[i]) {
            max = A[i];
        }
    }
    return max;
}

// Reverse using two pointers i and j
// Swap the elements till i < j
void Array::Reverse() {
    int i = 0, j = length-1;
    while (i < j) {
        Swap(&A[i], &A[j]);
        i++;
        j--;
    }
}

// First copy the elements from Original array to temporary in reverse form
// Update the reversed values back to original array
void Array::ReverseWithAdditionalArray() {
    Array temp;
    for (int i = 0, j = length - 1; i < length; i++, j--) {
        temp.A[i] = A[j];
    }
    for (int i = 0; i < length; i++) {
        A[i] = temp.A[i];
    }
}

// Combining two sorted arrays
// Add the elements based on its sorted order
// Take i, j and k with initial value 0
// If A[i] < B[j] then store C[k] with A[i] else with B[j]
// Continue this till i < m and j < n
Array Array::Merge(Array& B) {
    Array C;
    int m = this->length;
    int n = B.GetLength();
    int i = 0, j = 0, k = 0;
    while(i < m && j < n) {
        if (A[i] < B.A[j]) {
            C.A[k++] = A[i++];
        }
        else {
            C.A[k++] = B.A[j++];
        }
    }
    while (i < m) {
            C.A[k++] = A[i++];
    }
    while (j < n) {
            C.A[k++] = B.A[j++];
    }
    C.length = k;
    return C;
}

// Rearranging positive elements in one side and negative elements in one side.
// May not be in sorted form
// Using three while loops are better than using 2 if conditions inside while loop
// It avoids rechecking of same element again and again
void Array::Rearrange() {
    int i = 0, j = length-1;
    while(i < j) {
        while (i < j && A[i] < 0) {
            i++;
        }
        while (i < j && A[j] >= 0) {
            j--;
        }
        if (i < j) {
            Swap(&A[i], &A[j]);
            i++;
            j--;
        }
    }
}

// Compare elements till i = length - 1
// Else will compare with Array out of bound value
bool Array::isSorted() const {
    for (int i = 0; i < length-1; i++) {
        if (A[i] > A[i + 1]) {
            return false;
        }
    }
    return true;
}

void Array::LeftShift() {
    for (int i = 0; i < length - 1; i++) {
        A[i] = A[i + 1];
    }
    A[length - 1] = 0; // Change the value to 0
}

void Array::RightShift() {
    for (int i = length - 1; i > 0; i--) {
        A[i] = A[i - 1];
    }
    A[0] = 0; // Change the value to 0
}

void Array::LeftRotate() {
    int value = A[0];
    for (int i = 0; i < length - 1; i++) {
        A[i] = A[i + 1];
    }
    A[length - 1] = value;
}

void Array::RightRotate() {
    int value = A[length - 1];
    for (int i = length - 1; i > 0; i--) {
        A[i] = A[i - 1];
    }
    A[0] = value;
}

int Array::LinearSearch(int element) const {
    for (int i = 0; i < length; i++) {
        if (A[i] == element) {
            return i;
        }
    }
    return -1;
}

// Search and move the element by one position earlier
// So that next search will take one time less than last search count
int Array::LinearSearchWithTransposition(int element) {
    for (int i = 0; i < length; i++) {
        if (A[i] == element) {
            if (i > 0) {
                Swap(&A[i], &A[i - 1]);
                return i - 1;   // Return i-1 after swapping
            }
            else {
                return i;    // If element is already at first position swapping is no need in that case return i
            }
        }
    }
    return -1;
}


int Array::LinearSearchWithMovetoHead(int element) {
    for (int i = 0; i < length; i++) {
        if (A[i] == element) {
            Swap(&A[i], &A[0]);
            return 0;   // Return 0th index, since the element would be swapped.
        }
    }
    return -1;
}

int Array::BinarySearch(int element) const {
    if (!isSorted()) {
        cerr << "Array is not sorted cannot perform Binary search on this" << endl;
        return -1;
    }
    int low = 0, high = length - 1, mid;
    while (low <= high) {
        mid = (low + high) / 2;
        if (A[mid] == element) {
            return mid;
        }
        else if (A[mid] > element) {
            high = mid - 1;
        }
        else {
            low = mid + 1;
        }
    }
    return -1;
}

// Union operation does merge all the element from A and B
// If there are same values in multiple array it will only copy them once
// Result will be stored in different array
Array Array::Union(Array& B) {
    if (this->isSorted() && B.isSorted()) {
        Array C;
        int i = 0, j = 0, k = 0;
        int m = this->length;
        int n = B.length;
        while (i < m && j < n) {
            if (A[i] == B.A[j]) {
                C.A[k++] = A[i++];
                j++;
            }
            else if (A[i] < B.A[j]) {
                C.A[k++] = A[i++];
            }
            else {
                C.A[k++] = B.A[j++];
            }
        }
        while (i < m) {
            C.A[k++] = A[i++];
        }
        while (j < n) {
            C.A[k++] = B.A[j++];
        }
        C.length = k;
        return C;
    }
    else {
        Array C;
        int m = this->length;
        int n = B.length;
        int i = 0, j = 0, k = 0;
        while (i < m) {
            C.A[k++] = A[i++];
        }
        C.length = k;
        for (; j < n; j++) {
            if (!C.Membership(B.A[j])) {
                C.A[k++] = B.A[j];
                C.length = k;
            }
        }
        C.length = k;
        return C;
    }
}

// Compares two array and copy only the elements which are common in both the arrays
Array Array::Intersection(Array& B) {
    if (this->isSorted() && B.isSorted()) {
        Array C;
        int i = 0, j = 0, k = 0;
        int m = this->length;
        int n = B.length;
        while (i < m && j < n) {
            if (A[i] == B.A[j]) {
                C.A[k++] = A[i++];
                j++;
            }
            else if (A[i] < B.A[j]) {
                i++;
            }
            else {
                j++;
            }
        }
        C.length = k;
        return C;
    }
    else {
        Array C;
        int m = this->length;
        int k = 0;
        for (int i = 0; i < m; i++) {
            if (B.Membership(A[i] && !C.Membership(A[i]))) {
                C.A[k++] = A[i];
            }
        }
        C.length = k;
        return C;
    }
}

// Stores all the element which are only in the first array.
// If any elements of A are also present in B, then it is not copied
Array Array::Difference(Array& B) {
    if (this->isSorted() && B.isSorted()) {
        Array C;
        int i = 0, j = 0, k = 0;
        int m = this->length;
        int n = B.length;
        while (i < m && j < n) {
            if (A[i] == B.A[j]) {
                i++;
                j++;
            }
            else if (A[i] < B.A[j]) {
                C.A[k++] = A[i++];
            }
            else {
                j++;
            }
        }
        while (i < m) {
            C.A[k++] = A[i++];
        }
        C.length = k;
        return C;
    }
    else {
        Array C;
        int m = this->length;
        int k = 0;
        for (int i = 0; i < m; i++) {
            if (!B.Membership(A[i] && !C.Membership(A[i]))) {
                C.A[k++] = A[i];
            }
        }
        C.length = k;
        return C;
    }
}

bool Array::Membership(int value) {
    for (int i = 0; i < length; i++) {
        if (A[i] == value) {
            return true;
        }
    }
    return false;
}

// Sorted array, to find missing a single element.
// Time complexity is O(n)
// Space Complexity is O(1)
int Array::MissingElementUsingDiff() {
    int diff = A[0] - 0;
    for (int i = 0; i < length; i++) {
        if (A[i] - i != diff) {
            return i + diff;
        }
    }
    return -1;
}

// Sorted array, to find multiple missing element
// Time complexity is O(n)
// Space Complexity is O(1), even though there are two loops, the other loop can be negligable as the number of iterations will be less
void Array::MultipleMissingElementsUsingDiff() {
    int diff = A[0] - 0;
    for (int i = 0; i < length; i++) {
        if(A[i] - i != diff) {
            while (diff < A[i] - 1) {
                cout << "Missing elements" << i + diff << endl;
                diff++;
            }
        }
    }
}

// Can be sorted or unsorted array
// Time complexity is O(n)
// Space Complexity is O(n) --> Should not be used when memory is critical
int Array::MissingElements() {
    int min = this->Min();
    int max = this->Max();
    // The comment lines were needed in gfg example's edge cases 
    // int size = max + 2;
    // std::memset(H, 0, size * sizeof(int));
    int* H = new int[max];
    std::memset(H, 0, max * sizeof(int));
    
    // If element has only one element and it is not 1, give element - 1.
    // If it is 1 then give next element which 2
    /*
    if (this->length == 1) {
        if(A[0] == 1) {
            return 2;
        }
        else {
            return A[0] + 1;
        }
    }
    */
    for (int i = 0; i < this->length; i++) {
        H[A[i]]++;
    }
    /*
    for(int i = 1; i <= max+1; i++) {
        if(H[i] == 0)
            delete[] H;
            return i;
    }
    */
    for (int i = min; i < max; i++) {
        if (H[i] == 0) {
            delete[] H;
            return i;
        }
    }
    delete[] H;
    return -1;
}

// This works for unsorted arrays
// Each elements frequency is updated to a map, stores key, value
// Key is element and value is its occurence

// Time complexity is O(n)
// Space Complexity is O(n)
std::vector<int> Array::DuplicatesUsingHashing() {
    std::map<int,int> frequency;
    std::vector<int> duplicates;

    for (int i = 0; i < length; i++) {
        frequency[A[i]]++;
    }

    for (const auto& pair : frequency) {
        if (pair.second > 1) {
            duplicates.push_back(pair.first);
        }
    }
    return duplicates;
}

std::vector<int> Array::DuplicatesUsingCompare() {
    std::vector<int> duplicates;
    for (int i = 0; i < length-1; i++) { // check for length - 1, since we check i+1 inside the loop
        if (A[i] == A[i + 1]) {
            int j = i + 1;
            while (j < length && A[i] == A[j]) { // if element is repeated continuously, we have to display it once and jump to next non repeated element
                j++;
            }
            duplicates.push_back(A[i]);
            i = j - 1; // Increment i till j-1, so it becomes i++ again then points to next element after repeat check
        }
    }
    return duplicates;
}

// Using Hash way
// Find the element target-i if its not equal to 0, then already duplicate is found
// Else loop till the end of elements and increase hash[A[i]]++
void Array::FindPairOfElementsWithSumUsingHash(int target) {
    std::unordered_map <int,int> hash;
    for (int i = 0; i < length; i++) {
        int complement = target - A[i];
        if (hash.find(complement) != hash.end()) { // Once the element is set and next time diff is found, it will make the sum
            cout << "Element " << A[i] << " " << target - A[i] << " Will make sum: " << target << endl;
        }
        hash[A[i]]++; // First condition will make the element set
    }
}

// Using Brute Force way
// Iterate using 2 loops find diff = target - A[i]
// Then find diff == A[j] till the end of elements
void Array::FindPairOfElementsWithSumUsingTwoLoops(int target) {
    for (int i = 0; i < length; i++) {
        int diff = target - A[i];
        for (int j = i + 1; j < length; j++) {
            if (diff == A[j]) {
                cout << "Element " << A[i] << " " << A[j] << " Will make sum: " << target << endl;
            }
        }
    }
}

void Array::FindMaxAndMin() {
    int min = A[0];
    int max = A[0];
    for (int i = 1; i < length; i++) {
        if (min > A[i]) {
            min = A[i];
        }
        if (max < A[i]) {
            max = A[i];
        }
    }
}

void display_menu() {
    cout << "Options" << endl;
    cout << "0. Search Operations" << endl;
    cout << "1. Append" << endl;
    //cout << "1. Missing Element" << endl;
    cout << "2. Insert" << endl;
    cout << "3. Delete" << endl;
    cout << "4. Merge" << endl;
    cout << "5. Rearrange" << endl;
    cout << "6. Reverse" << endl;
    cout << "7. Shift Operations" << endl;
    cout << "8. Print Array Details" << endl;
    cout << "9. Set Operations" << endl;
}

int main() {
    int size;
    cout << "Enter the maximum size of array" << endl;
    cin >> size;
    Array arr(size), arr2(10);
    arr.Create();

    bool to_continue = true;
    while (to_continue) {
        cout << endl;
        display_menu();

        char ch;
        cin >> ch;
        switch (ch) {
            case '0': {
                char op;
                cout << "Select the Search operations" << endl;
                cout << "a. Linear Search with Transposition" << endl;
                cout << "b. Linear Search with Move to Head" << endl;
                cout << "c. Linear Search" << endl;
                cout << "d. Binary Search" << endl;

                cin >> op;
                int value = 0;
                cout << "Enter key for searching" << endl;
                cin >> value;
                switch (op) {
                    case 'a':
                        cout << arr.LinearSearchWithTransposition(value) << endl;
                        break;
                    case 'b' :
                        cout << arr.LinearSearchWithMovetoHead(value) << endl;
                        break;
                    case 'c':
                        cout << arr.LinearSearch(value) << endl;
                        break;
                    case 'd':
                        cout << arr.BinarySearch(value) << endl;
                        break;
                    default:
                        cout << "Invalid choice" << endl;
                        break;
                }
                break;
            }
            case '1': {
                int value;
                cout << "Enter element to append: ";
                cin >> value;
                arr.MissingElements();
                break;
            }
            case '2': {
                int value;
                cout << endl << "Enter element to insert: ";
                cin >> value;
                arr.Insert(value);
                break;
            }
            case '3': {
                int index;
                cout << endl << "Enter the index of the element to be deleted: ";
                cin >> index;
                arr.Delete(index);
                break;
            }
            case '4': {
                arr2.Create();
                cout << "First array" << endl;
                arr.Display();
                cout << "Second array" << endl;
                arr2.Display();
                Array C = arr.Merge(arr2);
                cout << "Array C after merging arr1 and arr2" << endl;
                C.Display();
                break;
            }
            case '5': {
                cout << endl << "Rearranging array elements into Negatives and Positives" << endl;
                arr.Rearrange();
                arr.Display();
                break;
            }
            case '6': {
                cout << endl << "Reversing the Array";
                cout << "Array before reveresal" << endl;
                arr.Display();
                cout << "Array after reveresal" << endl;
                arr.Reverse();
                arr.Display();
                break;
            }
            case '7': {
                char op;
                cout << "Select the Shift operations" << endl;
                cout << "a. Left Shift" << endl;
                cout << "b. Right Shift" << endl;
                cout << "c. Left Rotate" << endl;
                cout << "d. Right Rotate" << endl;

                cin >> op;
                switch (op) {
                case 'a':
                    arr.LeftShift();
                    break;
                case 'b':
                    arr.RightShift();
                    break;
                case 'c':
                    arr.LeftRotate();
                    break;
                case 'd':
                    arr.RightRotate();
                    break;
                default:
                    cout << "Invalid choice" << endl;
                    break;
                }
                arr.Display();
                break;
            }
            case '8': {
                cout << "Details of Array:" << endl;
                arr.Display();
                cout << "Array Sum: " << arr.Sum() << endl;
                cout << "Array Avg: " << arr.Avg() << endl;
                cout << "Minimum element in the array: " << arr.Min() << endl;
                cout << "Maximum element in the array: " << arr.Max() << endl;
                cout << "Current length: " << arr.GetLength() << endl;
                if (!arr.isSorted()) {
                    cout << "Array is not sorted" << endl;
                }
                else {
                    cout << "Array is sorted" << endl;
                }
                break;
            }
            case '9': {
                char op;
                cout << "Select the Set operations" << endl;
                cout << "a. Union" << endl;
                cout << "b. Intersection" << endl;
                cout << "c. Difference" << endl;
                cout << "d. Check Set Membership" << endl;
                cin >> op;
                Array arr3;
                switch (op) {
                case 'a': {
                    arr3.Create();
                    Array C = arr.Union(arr3);
                    C.Display();
                    break;
                }
                case 'b': {
                    arr3.Create();
                    Array C = arr.Intersection(arr3);
                    C.Display();
                    break;
                }
                case 'c': {
                    arr3.Create();
                    Array C = arr.Difference(arr3);
                    C.Display();
                    break;
                }
                case 'd': {
                    int value;
                    cout << "Enter the value to find membership" << endl;
                    cin >> value;
                    cout << arr.Membership(value) << endl;
                    break;
                }
                default:
                    cout << "Invalid set operation" << endl;
                    break;
                }
                break;
            }
            default: {
                cout << "Invalid operation" << endl;
                break;
            }
        }
        cout << "Do you want to perform another operation? (1 = Yes, 0 = No): ";
        int cont;
        cin >> cont;
        to_continue = (cont == 1);
    }
    return 0;
}
