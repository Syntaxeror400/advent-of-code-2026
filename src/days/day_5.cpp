#include "../common/utils.hpp"
#include "../common/chrono.hpp"

#include <cmath>
#include <cstddef>
#include <ostream>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

class Button{
	enum class Type{
		none,
		append,
		multiply,
		divide,
		octal,
		replace,
		backspace
	};

	Type type = Type::none;
	string rplc_A = "", rplc_B = "";
	int A=-1;

public:
	Button(string info){
		if(info.size() < 3)
			throw runtime_error("String "+info+" invalid, expected format for Button creation : [A] or [*A] or [/A] or [oct] or [A->B] or [bksp]");

		// Tirmming '[' and ']'
		info = info.substr(1,info.size()-2);

		if(info == "oct"){
			type = Type::octal;

		}else if(info == "bksp"){
			type = Type::backspace;

		}else if(info[0] == '*'){
			type = Type::multiply;
			A = stoi(info.substr(1,info.size()-1));

		}else if(info[0] == '/'){
			type = Type::divide;
			A = stoi(info.substr(1,info.size()-1));
			if( A == 0 )
				throw runtime_error("Cannot create divide Button with value 0");

		}else if( info.find('>') != info.npos ){
			size_t arrow_pos = info.find('>');
			type = Type::replace;
			rplc_A = info.substr(0, arrow_pos-1);
			rplc_B = info.substr(arrow_pos+1, info.size() - (arrow_pos+1));

		}else{
			type = Type::append;
			A = stoi(info);
		}
	}

	void press(int& value){
		switch(type){
		case Type::append:
			buttonAppend(value);
			return;
		case Type::multiply:
			buttonMultiply(value);
			return;
		case Type::divide:
			buttonDivide(value);
			return;
		case Type::octal:
			buttonOctal(value);
			return;
		case Type::replace:
			buttonReplace(value);
			return;
		case Type::backspace:
			buttonBackspace(value);
			return;

		default:
		case Type::none:
			throw runtime_error("Cannot use a button with no assigned function.");
		}
	}

	string toString(){
		switch(type){
		case Type::append:
			return "["+to_string(A)+"]";
		case Type::multiply:
			return "[*"+to_string(A)+"]";
		case Type::divide:
			return "[/"+to_string(A)+"]";
		case Type::octal:
			return "[oct]";
		case Type::replace:
			return "["+rplc_A+"->"+rplc_B+"]";
		case Type::backspace:
			return "[bksp]";

		default:
		case Type::none:
			return "[NONE]";
		}
	}

	friend ostream& operator<<(ostream& os, Button b){
		return os << b.toString();
	}

private:
	void buttonAppend(int& value){
		value = 10*value + A;
	}

	void buttonMultiply(int& value){
		value = value*A;
	}

	void buttonDivide(int& value){
		value = value/A;
	}

	void buttonOctal(int& value){
		int ret = 0, max_pow = 1;

		if(value < 8)
			return;

		// Looking for heighest power of 8 to consider (ie number of digits)
		while( pow(8, max_pow) < value )
			max_pow++;

		// Building the value
		while( max_pow >= 0 ){
			ret *= 10;

			ret += value / int(pow(8, max_pow));
			value = value % int(pow(8, max_pow));

			max_pow--;
		}

		value = ret;
	}

	void buttonReplace(int& value){
		string value_str = to_string(value), ret_str = "";
		size_t i=0;

		while( i <= value_str.size() - rplc_A.size()){
			if( value_str.substr(i, rplc_A.size()) == rplc_A ){
				ret_str += rplc_B;
				i += rplc_A.size();
			}else{
				ret_str += value_str[i];
				i++;
			}
		}

		value = stoi(ret_str);
	}

	void buttonBackspace(int& value){
		value = value/10;
	}
};

int main(){
	Chrono chrono;
	cout << "Advent Code - Day 5 !\n" << endl;

	// string intput_str = "[9] [*9] [/2] [1->9] [oct] [bksp]";
	string intput_str = readAllFile(getInputName(5))[0];

	vector<Button> buttons {};

	size_t first_bracket, second_bracket = 0;
	while( true ){
		first_bracket = intput_str.find('[', second_bracket);
		second_bracket = intput_str.find(']', first_bracket);
		if( second_bracket == intput_str.npos)
			break;

		buttons.emplace_back(intput_str.substr(first_bracket, second_bracket-first_bracket+1));
	}

	cout << "All buttons : ";
	printArray(buttons, -1, " ");
	cout << endl;

	size_t max_depth = 3, curr_idx;
	vector<size_t> combinaison;
	set<int> results;

	// No buttons
	results.insert(0);

	size_t depth=1;
	while( depth <= max_depth ){
		int value = 0;
		if( combinaison.size() < depth )
			combinaison.push_back(0);

		// Pressing buttons and
		for(size_t i=0; i<depth; i++)
			buttons[combinaison[i]].press(value);

		results.insert(value);

		// Next button combinaison
		for(curr_idx= 0; curr_idx<depth; curr_idx++)
			if(combinaison[curr_idx] + 1 < buttons.size() ){
				combinaison[curr_idx]++;
				break;
			}else
				combinaison[curr_idx] = 0;

		if( curr_idx == depth )
			depth++;	// For loop reached end, all buttons tried once already
	}

	int sum = 0;
	for(int i : results)
		sum += i;

	cout << "Sum of all times obtainable with 3 button presses : " << sum << endl;

	cout << "Done in " << chrono.getTime() << "s" << endl;
}
