#pragma once

#include <string>

class Strings
{
private:
	std::string str;

public:
	Strings() : str{ "Unknown" } {
	}
	Strings(std::string str) : str{ str } {

	}

	std::string GetName();
	void SetName(std::string str);	

	std::string ChangeCase();
	void CountVowelsAndConstants();
	std::string ReverseString();
	bool PalindromeCheck();
	void FindingDuplicates();
	void FindingDuplicatesUsingBitwise();
	bool CheckAnagram(std::string other);

};

