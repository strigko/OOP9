#include <iostream>
#include <string>
using namespace std;

string compressText(const string& s) {
    string result;
    bool space = false;
    for (char c : s) {
        if (c == ' ') {
            space = true;
        }
        else {
            if (!result.empty() && space) result += ' ';
            result += c;
            space = false;
        }
    }
    return result;
}

string removeComments(const string& code) {
    string result;
    bool inBlock = false, inLine = false;
    for (size_t i = 0; i < code.size(); i++) {
        if (!inBlock && !inLine && i + 1 < code.size() && code[i] == '/' && code[i + 1] == '/') {
            inLine = true; i++;
        }
        else if (!inBlock && !inLine && i + 1 < code.size() && code[i] == '/' && code[i + 1] == '*') {
            inBlock = true; i++;
        }
        else if (inLine && code[i] == '\n') {
            inLine = false;
            result += '\n';
        }
        else if (inBlock && i + 1 < code.size() && code[i] == '*' && code[i + 1] == '/') {
            inBlock = false; i++;
        }
        else if (!inBlock && !inLine) {
            result += code[i];
        }
    }
    return result;
}

string highlight(const string& text, const string& pattern) {
    string result;
    size_t pos = 0, found;
    while((found=text.find(pattern,pos))!= string::npos){
        result += text.substr(pos, found - pos);
        result += "(", pattern, ")";
        pos = found + pattern.size();
    }
    result += text.substr(pos);
    return result;
}

void parsePath(string path) {
    for (char& c : path) {
        if (c == '\\') c = '/';
    }

    size_t posSlash = path.find_last_of('/');
    string folderPath = (posSlash == string::npos ? "" : path.substr(0, posSlash));
    string lastFolder;
    if (posSlash != string::npos) {
        size_t posPrevSlash = path.find_last_of('/', posSlash - 1);
        if (posPrevSlash != string::npos)
            lastFolder = path.substr(posPrevSlash + 1, posSlash - posPrevSlash - 1);
    }

    string fileWithExt = (posSlash == string::npos ? path : path.substr(posSlash + 1));

    size_t posDot = fileWithExt.find_last_of('.');
    string extension = (posDot == string::npos ? "" : fileWithExt.substr(posDot));
    string filenameOnly = (posDot == string::npos ? fileWithExt : fileWithExt.substr(0, posDot));

    cout << "a) " << folderPath << endl;
    cout << "b) " << lastFolder << endl;
    cout << "c) " << fileWithExt << endl;
    cout << "d) " << extension << endl;
    cout << "e) " << filenameOnly << endl;
}

int main() {
    while (true) {
        int choice = 0;
        cout << "Enter ur choice:(1,2,3,6; 0 - exit) ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string s = "   Here     is   an example   ";
            cout << "[" << compressText(s) << "]" << endl;
        }
        else if (choice == 2) {
            cout << "Enter code(a few sentences, finish - Ctrl+Z):\n";
            string s1, code;
            while (getline(cin, s1)) code += s1 + "\n";
            cout << "W/o comments:\n" << removeComments(code);
            cin.clear();
        }
        else if (choice == 3) {
            cout << "Enter row: ";
            string text; getline(cin, text);
            cout << "Enter underRow: ";
            string pat; getline(cin, pat);
            cout << "Result: " << highlight(text, pat) << endl;
        }
        else if (choice == 6) {
            cout << "Enter path to file: ";
            string path; getline(cin, path);
            parsePath(path);
        }
        else if (choice == 0) {
            break;
        }
    }
}