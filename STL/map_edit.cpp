#include "map_edit.h"
#include <fstream>
#include <string>

char* map_edit::Lowercase(char* str1)
{
	if (int(*str1) >= 65 && int(*str1) <= 90) {
		char* temp = new char(*str1 + 32);
		return temp;
	}

	else {
		return str1;
	}
}

map_edit::map_edit(string filename)
{

	ifstream file(filename, ios::in);

	string line;

	string word;

	string dividors(", .:[](){}!?");
	getline(file, line);
	for (int i = 0; i < line.size()+1; i++) {
		bool skip = false;
		bool skip_it = false;
		for (int j = 0; j < dividors.size(); j++) {
			if (line[i] == dividors[j] || i == line.size() ) {
				skip = true;
				if (word == string() && skip) {
					skip_it = true;
				}
				break;
			}
		}
		if (skip_it) {
			continue;
		}
		if (skip) {
			string made_word = word;
			word = string();

			for (int j = 0; j < made_word.size(); j++) {
				made_word[j] = *(Lowercase(&(made_word[j])));
			}

			map<string, int>::iterator map_it;

			bool same = false;

			for (map_it = word_count.begin(); map_it != word_count.end(); ++map_it) {
				if (map_it->first == made_word) {
					map_it->second++;
					same = true;
				}
			}

			if (!same) {
				word_count.insert(pair<string, int>(made_word, 1));
			}
			continue;
		}
		word += line[i];
	}
	file.close();
}

void map_edit::print_map()
{
	for (map<string, int>::iterator map_it = word_count.begin(); map_it != word_count.end(); ++map_it) {
		cout << "{ " << map_it->first << ": " << map_it->second << " }" << endl;
	}
	cout << endl;
}

void map_edit::most_used_word()
{
	int biggest_num = 0;
	
	for (map<string, int>::iterator map_it = word_count.begin(); map_it != word_count.end(); ++map_it) {
		if (biggest_num < map_it->second) {
			biggest_num = map_it->second;
		}
	}

	for (map<string, int>::iterator map_it = word_count.begin(); map_it != word_count.end(); ++map_it) {
		if (map_it->second == biggest_num) {
			cout << "{ " << map_it->first << ": " << map_it->second << " }" << endl;
		}
	}
	cout << endl;
}

void map_edit::print_to_file()
{
	ofstream file("Output.txt", ios::out);

	for (map<string, int>::iterator map_it = word_count.begin(); map_it != word_count.end(); ++map_it) {
		string line;
		line += string("{ \"") + map_it->first + string("\" : ");

		int digits = 0;
		for (int i = 1;; i++) {
			int power = pow(10, digits);
			if (map_it->second != map_it->second % power) {
				digits++;
			}
			else {
				break;
			}
		}

		for (int i = digits; i != 0; i--) {
			int power = pow(10, digits);
			int numb = (map_it->second % power) / (power / 10);
			numb += 48;
			char c = char(numb);
			line += c;
		}

		line += string(" }\n");

		file.write(line.c_str(), line.size());
	}
	file.close();


}
