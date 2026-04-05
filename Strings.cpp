#include "Strings.h"
#include <iostream>
#include <unordered_map>
#include <unordered_set>

std::string Strings::GetName() {
	return str;
}

void Strings::SetName(std::string str) {
	str = str;
}

std::string Strings::ChangeCase() {
	for (char& c : str) {
		if (c >= 65 && c <= 90) {
			c += 32;
		}
		else if (c >= 97 && c <= 122) {
			c -= 32;
		}
	}
	return str;
}

void Strings::CountVowelsAndConstants() {
	int vCount = 0;
	int cCount = 0;
	for (const char& c : str) {
		if ((c == 'A') || (c == 'a') ||
			(c == 'E') || (c == 'e') ||
			(c == 'I') || (c == 'i') ||
			(c == 'O') || (c == 'o') ||
			(c == 'U') || (c == 'u')) {
			vCount++;
		}
		else if ((c >= 65 && c <= 90) || (c >= 98 && c <= 122)) {
			cCount++;
		}
	}
	std::cout << "Vowels count: " << vCount << " Consonents count: " << cCount << std::endl;
}

std::string Strings::ReverseString() {
	for (int i = 0, j = str.size() - 1; i < j; i++, j--) {
		char temp = str[i];
		str[i] = str[j];
		str[j] = temp;
	}
	return str;
}

bool Strings::PalindromeCheck() {
	std::string rev;
	for (int i = str.size() - 1; i >= 0; i--) {
		rev.push_back(str[i]);
	}
	return(rev == str);
}

void Strings::FindingDuplicates() {
	std::unordered_map <char, int> hash;
	std::unordered_set <char> res;
	for (const char& c : str) {
		hash[c]++;
	}
	for (const char& c : str) {
		if (hash[c] > 1) {
			if (res.find(c) == res.end()) {
				res.insert(c);
			}
		}
	}
	for (char i : res) {
		std::cout << "Duplicated element using map" <<  i << std::endl;
	}
}

// In this we cannot count the duplicate times we can only find if its duplicated or not
// Use any 4 bytes data type to store the occurence. ( 26 characters need to be stored, so min 4 bytes is needed)
// Rest 6-7 bytes are unused.
// First find the difference then perform Bit Masking( Bit AND), to find if the bit is already set or not.
// If its set then just print
// Else update the Hash using Bit Merging(Bit OR)
void Strings::FindingDuplicatesUsingBitwise() {
	int H = 0, x = 0;
	for (int i = 0; i < str.size(); i++) {
		x = 1;
		x = x << (str[i] - 97);
		if ((x & H) > 0) {
			std::cout << "Duplicated element using Hash" << str[i] << std::endl;
		}
		else {
			H = (x | H);
		}
	}
}

bool Strings::CheckAnagram(std::string other) {
	if (str.size() != other.size())
		return false;
	std::unordered_map <char, int> hash;
	for (const char& c : str) {
		hash[c]++;
	}
	for (const char& c : other) {
		hash[c]--;
	}
	for (const auto& pair : hash) {
		if (pair.second != 0) {
			return false;
		}
	}
	return true;
}

int main() {
	Strings s("Keerthana");
	s.CountVowelsAndConstants();
	std::cout << s.ChangeCase() << std::endl;
	std::cout << s.ReverseString() << std::endl;
	if (s.PalindromeCheck()) {
		std::cout << "Palindrome" << std::endl;
	}
	else {
		std::cout << "Not palindrome " << std::endl;
	}
	s.FindingDuplicates();
	s.FindingDuplicatesUsingBitwise();
	std::cout << s.CheckAnagram("ANAHTREEk") << std::endl;
	std::cout << s.CheckAnagram("ANAHTRk") << std::endl;
}