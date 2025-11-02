#include <iostream>
#include "map_edit.h"

char* Lowercase(char* str1)
{
	if (int(*str1) >= 65 && int(*str1) <= 90) {
		char* temp = new char(*str1 + 32);
		return temp;
	}

	else {
		return str1;
	}
}

using namespace std;

int main() {

	map_edit vocab("Text.txt");

	vocab.print_map();
	
	vocab.most_used_word();

	vocab.print_to_file();
}