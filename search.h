#ifndef SEARCH_H
#define SEARCH_H

#include <string>
#include <vector>

using namespace std;

vector<int> linearSearch(const string& text, const string& pattern);
vector<int> kmpSearch(const string& text, const string& pattern);
vector<int> boyerMooreSearch(const string& text, const string& pattern);

#endif