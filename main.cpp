/*
 *Brandon Baier
 *Assignment 2 part 2
 *Taking in a pre-made file (commands.txt) and parsing through each line for an operator
 *Outputting the results in each line into a separate text file (parsingresults.txt)
 *
 */


#include <iostream>
#include <fstream>
#include <string>
#include <bits/stdc++.h>
#include <map>
#include <array>

using namespace std;

void create_commands_file() {
    ofstream com_file("commands.txt");
    string lines[5] = {"ls -l", "ps | grep alnaeli", "./analyzer > analysis.txt",
                    "wc -w < inputfile.txt", "cat file.txt file2.txt"};
    for (int i = 0; i < 5; i++) {
        com_file << lines[i] << endl;
    }
}

// tokenize the current line being read
vector <string> getTokenVector(string userLine) {
    vector<string> token_vec;

    stringstream streamObj = stringstream (userLine);
    string currentToken;
    while(streamObj>> currentToken)
        token_vec.push_back(currentToken);
    return token_vec;
}

// checking for  unix commands (|, <, or >)
string check_for_char(vector <string> line, string hunt_var) {
    string output = "undef";
    int pos = -1;
    for (int x = 0; x < line.size(); x++) {
        for (int y = 0; y < line[x].length(); y++) {
            if (line[x].find(hunt_var) != string::npos) { // find the first instance of character, ignore others
                pos = x;
            }
        }
    }

    if (pos == -1) {
    output = {"No " +  hunt_var};
    }
    else {
        output = {hunt_var + " found in position " + to_string(pos)};
    }
    return output;
}



int main() {

    create_commands_file(); // creates the command.txt file needed for parsing

    string commands_input = "commands.txt";
    ifstream input_doc;
    input_doc.open(commands_input);
    bool file_open = input_doc.is_open();
    if (!input_doc.is_open()) { // user typed in wrong file
        cout << "Couldn't open the file\n";
        input_doc.close();

    } else {
        ofstream results_output("parsing_results.txt");

        // for each line in
        string line;
        map<string, string> search_key = {{"input_redir", "<"}, {"out_redir", ">"}, {"pipe", "|"}};
        int i = 0;
        while (getline(input_doc, line)) {
            // split the line into a vector<string>
            vector<string> token_vec = getTokenVector(line);

            //for the # of values in each vector
            string pipe_check = check_for_char(token_vec, search_key["pipe"]);
            string in_redir_check = check_for_char(token_vec, search_key["input_redir"]);;
            string out_redir_check = check_for_char(token_vec, search_key["out_redir"]);;

            string out_msg {"Command " + to_string(i) + ": " + pipe_check + ", " +
                            in_redir_check + ", " + out_redir_check};
            results_output << out_msg << endl;
            i++;
        }
        input_doc.close();
        results_output.close();
    }



    return 0;

}