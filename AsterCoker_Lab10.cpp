#include <regex>
#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <utility>
#include <filesystem>

using namespace std;

vector<pair<string,string>> parse(string filename) { //get list of num pairs
    ifstream infile(filename);
    string line;
    vector<pair<string,string>> nums;
    regex pattern(R"ok(([\+|-]?\d+.?\d*\b)\s+([\+|-]?\d+.?\d*\b))ok");
    int linecount = 1;
    while (getline(infile,line)) { //read line by line
        smatch matches;
        pair<string,string> foundpair;
        if (regex_search(line, matches, pattern)) {
           foundpair.first = matches.str(1);
           foundpair.second = matches.str(2);
           nums.push_back(foundpair);
        }
        else cout << "Invalid number(s) on line " << linecount << endl;
        linecount++;
    }
    return nums;
}
string addnums(string num1, string num2) { //add obtained strings
    //add decimals to nums with no decimal
    if (num1.find('.')==string::npos) num1 += ".0";
    if (num2.find('.')==string::npos) num2 += ".0";
    //check, store, remove signs
    bool num1neg, num2neg = false;
    num1neg = (num1[0] == '-');
    num2neg = (num2[0] == '-');
    if ((num1[0] == '-') || (num1[0] == '+')) num1 = num1.substr(1);
    if ((num2[0] == '-') || (num2[0] == '+')) num2 = num2.substr(1);
    // split at decimal
    string num1int = num1.substr(0,num1.find('.'));
    string num1dec = num1.substr(num1.find('.'));
    string num2int = num2.substr(0,num2.find('.'));
    string num2dec = num2.substr(num2.find('.'));
    //add zeros to match length on both 
    while (num1dec.length()<num2dec.length()) num1dec += '0'; //if num2dec is longer
    while (num2dec.length()<num1dec.length()) num2dec += '0'; //if num1dec is longer
    while (num1int.length()<num2int.length()) num1int = '0' + num1int; //if num2int is longer
    while (num2int.length()<num1int.length()) num2int = '0' + num2int;
    //join them again
    num1 = num1int + '.' + num1dec;
    num2 = num2int + '.' + num2dec;
    cout << "num1: " << num1 << endl << "num2: " << num2 << endl;
    if (num1.compare(num2)<0) { //if num1<num2,swap so num1 is bigger
        string temp = num1;
        num1 = num2;
        num2 = temp;
        bool signtemp = num1neg;
        num1neg = num2neg;
        num2neg = signtemp;
    }
    //iterate over every character, storing carry between loops. 
    int carry = 0;
    string sum;
    for (int i = num1.length() - 1; i >= 0; (--(++i))--) {
        if (num1[i]=='.') {
            sum = '.' + sum;
            continue;
        }
        //"offset from char 0"
        int num1val = num1[i] - '0';
        int num2val = num2[i] - '0';
        int val; //sum 
        if (num1neg != num2neg) val = num1val-num2val+carry;
        else val = num1val+num2val+carry;
        int carry = 0;
        if (val > 9) {
            carry = 1;
            val = val-10;
        }
        if (val < 0) {
            carry = -1;
            val = val+10;
        }
        //store character in sum
        char valchar = '0'+val;
        sum = valchar + sum;
    }
    //remove extra zeroes from start and end
    while (sum[0] == '0') sum = sum.erase(0);
    while (sum[sum.length()-1] == '0') sum.erase(sum.length()-1);
    //add negative sign- since num1 is bigger, sum will always be negative if it is 
    if (num1neg) sum = '-'+sum;
    return sum;
}

void testOutput(string num1, string num2) { //validate output by double checking by adding doubles. 
    //doing illegal double casting exclusively for testing purposes
    double dub1 = stod(num1);
    double dub2 = stod(num2);
    if (((dub1+dub2) - stod(addnums(num1,num2)))>0.1) //if there's a margin of error of above 0.2
        cout << "WARNING!!!!!!!!!! THERE IS AN ISSUE WITH " << num1 << " AND " << num2 << "!!!!!!!!!!!!!!" << endl;
}

int main(){
    string filename;
    // do {
    //     cout << "Enter your filename: " << endl;
    //     cin >> filename;
    //     cin.ignore();
    //     cin.clear();
    // } while (!filesystem::exists(filename) || filename.empty());
    filename = "test.txt";
    vector<pair<string,string>> nums = parse(filename);
    for (auto& pear : nums) { //pair. pear. haha. 
        cout << pear.first << " + "<< pear.second<< " = " << addnums(pear.first,pear.second) << endl;
        // testOutput(pear.first,pear.second);
    }
    return 0;
}