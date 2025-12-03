#include<iostream>
#include<vector>
#include<fstream>
using namespace std;

void solvePart1(vector<string> &actions) {
	int dialPos = 50, ans = 0;
	for(string action: actions) {
		int delta = stoi(action.substr(1));
		if (action[0] == 'L')	delta = -delta;
		dialPos = (dialPos + delta + 10000) % 100;
		if (!dialPos) ans++;
	}	

	cout << ans << endl;
}

void solvePart2(vector<string> &actions) {
	int dialPos = 50, ans = 0;
	for(string action: actions) {
		bool isL = action[0] == 'L';
		int delta = stoi(action.substr(1));
		int firstZeroCost = isL ? dialPos : 100 - dialPos;
		if (firstZeroCost <= delta)	{
			if (firstZeroCost > 0) ans++;
			if (delta > firstZeroCost) 
				ans += (delta - firstZeroCost) / 100;
			int remains = (delta - firstZeroCost) % 100; 
			dialPos = isL ? (100 - remains) % 100 : remains;
		}
		else dialPos = isL ? dialPos - delta : dialPos + delta;
	}	

	cout << ans << endl;
}

int main(int argc, char* argv[]) {
	printf("argc = %d\n", argc);
	for (int i = 0; i < argc; i++) {
		printf("argv[%d] = %s\n", i, argv[i]);
	}

	if (argc < 3) {
		cout << "add argument to select what file to read" << endl;
		return 0;
	}
	string filename = "";

	if (string_view(argv[1]) == "puzzle") filename = "day01-puzzle.txt";
	else if (string_view(argv[1]) == "sample") filename = "day01-sample.txt";
	
	ifstream fin(filename);
	
	printf("Opening file %s\n", filename.c_str());

	vector<string> actions;	
	for(string action; fin >> action; ) {
		actions.push_back(action);
	}

	if (string_view(argv[2]) == "part1") solvePart1(actions);
	else if (string_view(argv[2]) == "part2") solvePart2(actions);
}
