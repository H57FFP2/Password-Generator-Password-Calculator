#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <sstream> 
#include <iomanip>
#include "header_dec.h"
#include <windows.h>

using std::cout;

const std::string alphabet[] = { "A","B","C","D","E","F","G","H","I","J","K","L","M", "N","O","P","Q","R","S","T","U","V","W","X","Y","Z" };
const std::string specialChar[] = { "~", "!", "@", "#", "$", "%", "^", "&", "*", "(", ")", "-", "+", "=", "{", "}", "[", "]", "|", ":", ";", ">", "<", ",", ".", "?", "/", "_"};


int main()
{
	std::string action;
	srand(time(0));


	while (true) {
	cout << "#############################################\n";
	cout << "// Password Generator & Password Strength // \n ";
	cout << "#############################################\n\n";

	cout << "Gen: Generate a password.\n";
	cout << "------------------------\n";
	cout << "Check: Check my password strength.\n";
	cout << "------------------------\n";
	cout << "Quit: Quit program.\n\n";

	cout << "Action: ";


	std::getline(std::cin, action);

	while (action.empty()) {
		cout << "input empty. Try again.\n";
		cout << "Action: ";
		std::getline(std::cin, action);
	}
	action = tolowerc(action);


	if (action.find("gen") != std::string::npos) {
		cout << "\n";
		while (true) {
			int16_t CharacterCount = passWordLength();
			std::string generated_password = gen_passWord(specialChar, alphabet, CharacterCount);
			cout << "Pass word: " << "[ " << generated_password << " ]." << "\n";
			cout << "Character count: " << CharacterCount << ".\n";
			pwdCracTime(generated_password);
			break;
		}
	continue;
	}


	else if (action.find("check") != std::string::npos) {

		while (true) {
			cout << "#############################################\n";
			cout << "// How long can you password can be cracked. // \n ";
			cout << "#############################################\n\n";

			cout << "Enter you're password and see how much time it takes\n";
			cout << "to crack it (with addional informations).\n\n";

			cout << "Enter you're password to start the process\n\n";
			cout << "Type 'Quit' to quit the process\n";

			std::string userPassword;
			cout << "Enter your password: ";
			std::getline(std::cin, userPassword);

				while (userPassword.empty()) {
					cout << "Input empty. Try again.\n";
					cout << "Enter your password: ";
					std::getline(std::cin, userPassword);
				}

				if (userPassword.find("Quit") != std::string::npos || userPassword.find("quit") != std::string::npos) {
					break;
				}

			pwdCracTime(userPassword);
			cout << "\n\n";
			continue;
		}
	}

	else if (action.find("quit") != std::string::npos) {
		cout << "Quitting";
		for (int16_t i = 0; i < 4; i++) {
			cout << ".";
			Sleep(50);
		}
		return 0;
	}
	else {
		cout << "Invalide input. Try again.\n";
		continue;
	}

	}
}

int16_t wichGroup() {
	int16_t result = rand() % 3 + 1;
	return result;
}

int16_t hwMuchCount() {
	return rand() % 3 + 1;
}

int16_t passWordLength() { return rand() % 13 + 8; }

std::string gen_passWord(const std::string specialChar[], const std::string alphabet[], int16_t passWordLenght) {
	std::string new_password;
	int16_t passwordCount = 0;

	while (passwordCount < passWordLenght) {
	int16_t randomGroup = wichGroup();
	if (randomGroup == 1) {
		randomGroup = wichGroup();
		new_password += genChar(randomGroup, alphabet);
	}
	else if (randomGroup == 2) {
		new_password += genSpeChar(specialChar);
	}
	else {
		new_password += std::to_string(rand() % 9);
	}
	passwordCount++;
	}


	return new_password;
}

std::string genChar(const int16_t wichGroup, const std::string alphabet[]) {
	std::string generatedPass;
	std::string randomLetter = alphabet[rand() % 26];

	if (wichGroup == 1) {
		generatedPass += randomLetter;
	}
	else {
		generatedPass += tolowerc(randomLetter);
	}

	return generatedPass;
}

std::string genSpeChar(const std::string specialChar[]) {
	std::string generatedPass;
	generatedPass += specialChar[rand() % 28];
	return generatedPass;
}

std::string tolowerc(std::string& text) {
	std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) { return std::tolower(c); });
	return text;
}

unsigned long long pwdStrengthSize(std::string& pwd) {
	bool hasLower = false, hasUpper = false, hasDigit = false, hasSymbol = false;

	for (char c : pwd) {
		if (std::islower(c)) hasLower = true;
		if (std::isupper(c)) hasUpper = true;
		if (std::isdigit(c)) hasDigit = true;
		else hasSymbol = false;
	}

	unsigned long long size = 0;
	if (hasLower) size += 26;
	if (hasUpper) size += 26;
	if (hasDigit) size += 10;
	if (hasSymbol) size += 28;

	return size;
}

void pwdCracTime(std::string userPassword) {
	unsigned long long pwdSize = pwdStrengthSize(userPassword);
	unsigned long long pwdLength = userPassword.size();

	long double combinations = pow((long double)pwdSize, (long double)pwdLength);

	long double seconds = combinations / 1e9; // 1e9 = 1 billion attempts/s

	cout << "Possible combinations: " << "[ " << (long double)combinations << " ].\n";
	cout << "Estimated time to brute-force password: " << readableTime(seconds) << "." << "\n";
	cout << "Symbol possibility size (a-z, A-z, 0-9 & 28 non-alphanumeric symbols): " << pwdSize << "\n\n";
}

std::string readableTime(long double seconds) {
	long double minutes = seconds / 60.0;
	if (minutes < 1.0)
		return std::to_string(seconds) + " seconds";

	long double hours = minutes / 60.0;
	if (hours < 1.0)
		return std::to_string((long long)minutes) + " minutes";

	long double days = hours / 24.0;
	if (days < 1.0)
		return std::to_string((long long)hours) + " hours";

	long double years = days / 365.0;
	if (years < 1.0)
		return std::to_string((long long)days) + " days";

	long double centuries = years / 100.0;
	if (centuries < 1.0)
		return std::to_string((long long)years) + " years";

	long double millennia = centuries / 10.0;
	if (millennia < 1.0)
		return std::to_string((long long)centuries) + " centuries";

	long double millionYears = millennia / 1000.0;
	if (millionYears < 1.0)
		return std::to_string((long long)millennia) + " millennia";

	long double billionYears = millionYears / 1000.0;
	if (billionYears < 1.0)
		return std::to_string((long long)millionYears) + " million years";

	return std::to_string((long long)billionYears) + " billion years";
}

