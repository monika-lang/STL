#pragma once
#include <iostream>
#include <map>

using namespace std;
class map_edit
{
	map<string, int> word_count;
	char* Lowercase(char*str1);
public:
	map_edit(string filename);

	void print_map();
	
	void most_used_word();

	void print_to_file();
};

