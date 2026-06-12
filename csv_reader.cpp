#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <variant>

using namespace std;
using Cell = variant<int, double, string>;

string filename;
vector<vector<Cell>> matrix;
string line;
string val;  
int h;
vector<string> it;
vector<Cell> row;
Cell newval;
int save_h;
int r;
int save_r;

int main(){
    cout << "Enter filename: " << endl; cin >> filename; 
    ifstream file(filename);
    if (!file.is_open()){
        cout << "Error to open the file!" << endl;
        return 1;
    }
    while (getline(file, line)){
        h = 0;
        stringstream ss(line);
        while (getline(ss, val, ',')){
            Cell newval = val;
            try{
                newval = stod(val);
                row.push_back(newval);
                if (r == 1){it.push_back("double");}
                else if (r == 0){h++; continue;}
                else if (it[h] != "double"){cout << "Error: " << h << " header; " << r << " row --- incorrect type." << endl;}
            } catch (...){
                try{
                    newval = stoi(val);
                    row.push_back(newval);
                    if (r == 1){it.push_back("double");}
                    else if (r == 0){h++; continue;}
                    else if (it[h] != "double"){cout << "Error: " << h << " header; " << r << " row --- incorrect type." << endl;}
                } catch (...){
                    newval = val;
                    row.push_back(newval);
                    if (r == 1){it.push_back("double");}
                    else if (r == 0){h++; continue;}
                    else if (it[h] != "double"){cout << "Error: " << h << " header; " << r << " row --- incorrect type." << endl;}
                }
            }
            h++;
        }
        matrix.push_back(row);
        row.clear();
        r++;
    }
    cout << "Rows: " << matrix.size() << endl;
    cout << "Types: " << it.size() << endl;
}