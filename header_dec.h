#pragma once

int16_t wichGroup();
int16_t hwMuchCount();
int16_t passWordLength();
std::string gen_passWord(const std::string specialChar[], const std::string alphabet[], int16_t passWordLenght);
std::string genChar(const int16_t wichGroup, const std::string alphabet[]);
std::string genSpeChar(const std::string specialChar[]);
std::string tolowerc(std::string& text);
unsigned long long pwdStrengthSize(std::string& pwd);
std::string readableTime(long double seconds);
void pwdCracTime(std::string userPassword);