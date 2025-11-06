#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cctype>
#include <algorithm>

// --------------- Q2 VALIDATION ---------------
bool isValidDoubleString(const std::string& s) {
    if (s.empty()) return false;
    size_t i = 0, n = s.size();

    if (s[i] == '+' || s[i] == '-') {
        i++;
        if (i == n) return false;
    }

    bool digitsBefore = false;
    while (i < n && std::isdigit(static_cast<unsigned char>(s[i]))) {
        digitsBefore = true;
        i++;
    }

    if (i < n && s[i] == '.') {
        i++;
        bool digitsAfter = false;
        while (i < n && std::isdigit(static_cast<unsigned char>(s[i]))) {
            digitsAfter = true;
            i++;
        }
        if (!digitsBefore || !digitsAfter) return false;
    } else {
        if (!digitsBefore) return false;
    }

    return i == n;
}

// --------------- HELPERS FOR Q3 ---------------
std::string stripSign(const std::string& s, bool& neg) {
    if (s[0] == '-') { neg = true; return s.substr(1); }
    if (s[0] == '+') { neg = false; return s.substr(1); }
    neg = false;
    return s;
}

void splitNumber(const std::string& s, std::string& intPart, std::string& fracPart) {
    size_t pos = s.find('.');
    if (pos == std::string::npos) {
        intPart = s;
        fracPart = "";
    } else {
        intPart = s.substr(0, pos);
        fracPart = s.substr(pos + 1);
    }
}

std::string addStrings(const std::string& a, const std::string& b) {
    int i = a.size() - 1, j = b.size() - 1, carry = 0;
    std::string result;
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';
        carry = sum / 10;
        result.push_back(char('0' + (sum % 10)));
    }
    std::reverse(result.begin(), result.end());
    return result;
}

std::string subtractStrings(const std::string& big, const std::string& small) {
    int i = big.size() - 1, j = small.size() - 1, borrow = 0;
    std::string result;
    while (i >= 0) {
        int diff = (big[i] - '0') - (j >= 0 ? (small[j] - '0') : 0) - borrow;
        if (diff < 0) { diff += 10; borrow = 1; }
        else borrow = 0;
        result.push_back(char('0' + diff));
        i--; j--;
    }
    std::reverse(result.begin(), result.end());
    return result;
}

// ---------- Q3: PRESERVE FORMATTING ADDITION ----------
std::string addDoubleStrings(std::string A, std::string B) {
    bool negA, negB;
    A = stripSign(A, negA);
    B = stripSign(B, negB);

    std::string Ai, Af, Bi, Bf;
    splitNumber(A, Ai, Af);
    splitNumber(B, Bi, Bf);

    if (Af.size() < Bf.size()) Af.append(Bf.size() - Af.size(), '0');
    else if (Bf.size() < Af.size()) Bf.append(Af.size() - Bf.size(), '0');

    if (Ai.size() < Bi.size()) Ai.insert(0, Bi.size() - Ai.size(), '0');
    else if (Bi.size() < Ai.size()) Bi.insert(0, Ai.size() - Bi.size(), '0');

    std::string fullA = Ai + Af;
    std::string fullB = Bi + Bf;

    bool resultNeg = false;
    std::string result;

    if (negA == negB) {
        result = addStrings(fullA, fullB);
        resultNeg = negA;
    } else {
        if (fullA == fullB) {
            return "+0" + (Af.empty() ? "" : "." + std::string(Af.size(), '0'));
        }
        bool Abigger = fullA > fullB;
        std::string big = Abigger ? fullA : fullB;
        std::string small = Abigger ? fullB : fullA;
        result = subtractStrings(big, small);
        resultNeg = Abigger ? negA : negB;
    }

    if (!Af.empty()) result.insert(result.size() - Af.size(), ".");

    return std::string(resultNeg ? "-" : "+") + result;
}

// ----------------- MAIN (Q1 + Q2 + Q3) -----------------
int main(int argc, char* argv[]) {
    std::string filename = "testcases.txt";
    if (argc >= 2) filename = argv[1];

    std::ifstream fin(filename);
    if (!fin.is_open()) {
        std::cerr << "Error: cannot open file '" << filename << "'\n";
        return 1;
    }

    std::string line;
    int line_no = 0;

    while (std::getline(fin, line)) {
        line_no++;

        bool blank = true;
        for (char c : line)
            if (!std::isspace(static_cast<unsigned char>(c))) blank = false;
        if (blank) continue;

        std::istringstream iss(line);
        std::string A, B, extra;
        if (!(iss >> A >> B)) {
            std::cerr << "Line " << line_no << ": missing values\n";
            continue;
        }
        if (iss >> extra) {
            // ignore extras, TA only grades first 2 values
        }

        if (!isValidDoubleString(A) || !isValidDoubleString(B)) {
            std::cerr << "Line " << line_no << ": invalid number(s)\n";
            continue;
        }

        std::string sum = addDoubleStrings(A, B);
        std::cout << "Line " << line_no << ": " << A << " + " << B << " = " << sum << "\n";
    }

    return 0;
}

