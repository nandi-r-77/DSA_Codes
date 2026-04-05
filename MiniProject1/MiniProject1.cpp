// MiniProject1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "Arrays.h"
#include "Strings.h"
#include "LinkedList.h"
#include <vector>
using namespace std;

int main()
{
    //Arrays a1(10);
    //a1.Create();
    //a1.Display();

    //Strings s1("Keerthana");
    //std::cout << s1.GetString() << std::endl;
    //std::cout << s1.CheckPalindrome() << std::endl;
    //
    //std::string s2 = "Keerthi";
    //std::cout << s1.CheckAnagram(s2) << std::endl;
    //s2 = "Keerthana";
    //std::cout << s1.CheckAnagram(s2) << std::endl;

    //s1.ChangeCase();
    //s1.CountVowelsAndConsonents();
    //s1.FindDuplicates();
    //s1.ReverseString();
    LinkedList list;

    cout << "===== CREATE TEST =====" << endl;

    // Empty list creation
    vector<int> emptyVec;
    list.Create(emptyVec);  // Should not crash
    list.Display();         // Should print "No elements"

    // Normal list creation
    vector<int> initialValues = { 10, 20, 30 };
    list.Create(initialValues);
    list.Display();  // Should print 10 20 30

    cout << "\n===== INSERT AT END TEST =====" << endl;

    list.InsertAtEnd(40);  // Insert at end
    list.InsertAtEnd(50);  // Insert at end
    list.Display();        // Should print 10 20 30 40 50

    cout << "\n===== INSERT AT POSITION TEST =====" << endl;

    list.InsertAtPosition(5, 1);     // Insert at head
    list.InsertAtPosition(35, 5);    // Insert in middle
    list.InsertAtPosition(60, 100);  // Invalid position (too far)
    list.InsertAtPosition(55, 0);    // Invalid position (zero)
    list.Display();                  // Should reflect successful inserts only

    cout << "\n===== DELETE BY VALUE TEST =====" << endl;

    list.DeleteByValue(35);  // Delete existing value
    list.DeleteByValue(10);  // Delete head
    list.DeleteByValue(999); // Delete non-existent value
    list.Display();

    cout << "\n===== DELETE BY POSITION TEST =====" << endl;

    list.DeleteByPosition(1);   // Delete head
    list.DeleteByPosition(3);   // Delete valid position
    list.DeleteByPosition(100); // Invalid (too far)
    list.DeleteByPosition(0);   // Invalid (zero)
    list.Display();

    cout << "\n===== SEARCH TEST =====" << endl;

    Node* found = list.Search(20);  // Should find
    if (found)
        cout << "Search successful: " << found->data << endl;
    else
        cout << "Search failed: 20 not found" << endl;

    found = list.Search(999);  // Should not find
    if (found)
        cout << "Search error: found nonexistent value" << endl;
    else
        cout << "Search correct: 999 not found" << endl;

    cout << "\n===== REVERSE TEST =====" << endl;

    list.Reverse();
    list.Display();

    cout << "\n===== DELETE EVERYTHING TEST =====" << endl;

    // Delete all elements one by one
    while (list.Search(0) != nullptr || list.Search(1) != nullptr || list.Search(2) != nullptr || list.Search(3) != nullptr) {
        list.DeleteByPosition(1);
    }

    list.Display();  // Should print "No elements"

    // Try deleting from empty list
    list.DeleteByValue(10);
    list.DeleteByPosition(1);
    list.Reverse();  // Reversing empty list
    list.Search(10); // Searching in empty list

    cout << "\n===== FINAL TEST =====" << endl;

    // Rebuild list and confirm functionality
    vector<int> rebuild = { 1, 2, 3 };
    list.Create(rebuild);
    list.Display();

    return 0;
}


// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
