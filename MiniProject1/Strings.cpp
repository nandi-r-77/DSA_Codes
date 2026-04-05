#include "Strings.h"
#include <unordered_map>
#include <unordered_set>
#include <iostream>

// Getters and Setters	
std::string Strings::GetString() {
	return str;
}

void Strings::SetString(std::string str) {
	this->str = str;
}

void Display(std::string& str) {
	for (char c: str) {
		std::cout << c;
	}
	std::cout << std::endl;
}

void Strings::ChangeCase() {
	for (int i = 0; i < str.size(); i++) {
		if (str[i] >= 65 && str[i] <= 90) {
			str[i] = str[i] + 32;
		}
		else if (str[i] >= 97 && str[i] <= 122) {
			str[i] = str[i] - 32;
		}
	}
	Display(str);
}

void Strings::CountVowelsAndConsonents() {
	int vowelsCount = 0, consonentsCount = 0;
	for (int i = 0; i < str.size(); i++) {
		if ((str[i] >= 65 && str[i] <= 90) || (str[i] >= 97 && str[i] <= 122)) {
			if (((str[i] == 'A') || (str[i] == 'a')) ||
				((str[i] == 'E') || (str[i] == 'e')) ||
				((str[i] == 'I') || (str[i] == 'i')) ||
				((str[i] == 'O') || (str[i] == 'o')) ||
				((str[i] == 'U') || (str[i] == 'u'))
				) {
				vowelsCount++;
			}
			else {
				consonentsCount++;
			}
		}
	}
	std::cout << "Vowels are: " << vowelsCount << " consonents are: " << consonentsCount << std::endl;
}

std::string Strings::ReverseString() {
	for (int i = 0, j = str.size() - 1; i < j; i++, j--) {
		char temp = str[i];
		str[i] = str[j];
		str[j] = temp;
	}
	std::cout << "Reversed string" << std::endl;
	Display(str);
	return str;
}

bool Strings::CheckPalindrome() {
	std::string revString;
	for (int i = str.size() - 1; i >= 0; i--) {
		revString.push_back(str[i]);
	}
	return revString == str ? true : false;
}

void Strings::FindDuplicates() {
	// Just to print the duplicate elements
	std::unordered_map<char, int> hash;
	for (const char& c : str) {
		hash[c]++;
	}
	for (const char& c : str) {
		if (hash[c] > 1) {
			std::cout << "Duplicate found: " << c << std::endl;
		}
	}

	// To remove the duplicate element (keeping its first occurence)
	std::unordered_set<char> seen;
	for (const char& c : str) {
			seen.insert(c);
	}
	std::cout << "String after removing duplicate:" << std::endl;
	for (const char& c : seen) {
		std::cout << c;
	}
	std::cout << std::endl;
}

bool Strings::CheckAnagram(std::string& other) {
	std::unordered_map<char, int> hash1;

	for (const char& c : str) {
		hash1[c]++;
	}
	for (const char& c : other) {
		hash1[c]--;
	}
	for (const auto& pair : hash1) {
		if (pair.second != 0)
			return false;
	}
	return true;
}