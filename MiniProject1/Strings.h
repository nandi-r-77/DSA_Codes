#pragma once
#include <string>

class Strings
{
private:
	std::string str;

public:
	// Constructor
	Strings(std::string str) : str{ str } {
	}
	
	// Getters and Setters	
	std::string GetString();
	void SetString(std::string str);

	void ChangeCase();
	void CountVowelsAndConsonents();

	std::string ReverseString();
	bool CheckPalindrome();

	void FindDuplicates();
	bool CheckAnagram(std::string& other);
};

