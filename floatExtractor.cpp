#include <iostream>
#include <string>
#include <cctype>
#include <iomanip>
#include <cmath>
#include <limits>

using namespace std;

double extractNumeric(const string& str) {
    int n = str.length();

    for (int i = 0; i < n; i++) {
        int j = i;

        // --- Step 1: optional sign ---
        int sign = 1;
        if (str[j] == '+' || str[j] == '-') {
            // only accept sign if followed by digit or '.'
            if (j + 1 < n && (isdigit(str[j + 1]) || str[j + 1] == '.')) {
                sign = (str[j] == '-') ? -1 : 1;
                j++;
            } else {
                continue;
            }
        }

        int start = j;

        // --- Step 2: integer part ---
        double intPart = 0;
        bool hasInt = false;

        while (j < n && isdigit(str[j])) {
            hasInt = true;
            intPart = intPart * 10 + (str[j] - '0');

            // overflow check
            if (intPart > numeric_limits<double>::max())
                return -999999.99;

            j++;
        }

        // --- Step 3: decimal part ---
        double fracPart = 0;
        double divisor = 1;
        bool hasFrac = false;

        if (j < n && str[j] == '.') {
            j++;
            int fracStart = j;

            while (j < n && isdigit(str[j])) {
                hasFrac = true;
                fracPart = fracPart * 10 + (str[j] - '0');
                divisor *= 10;
                j++;
            }

            // invalid if no digits before AND after '.'
            if (!hasInt && !hasFrac)
                continue;
        }

        if (!hasInt && !hasFrac)
            continue;

        double value = intPart + fracPart / divisor;

        // --- Step 4: exponent ---
        if (j < n && (str[j] == 'e' || str[j] == 'E')) {
            j++;

            // exponent sign
            int expSign = 1;
            if (j < n && (str[j] == '+' || str[j] == '-')) {
                expSign = (str[j] == '-') ? -1 : 1;
                j++;
            }

            // must have digits in exponent
            if (j >= n || !isdigit(str[j]))
                return -999999.99;

            int exponent = 0;
            while (j < n && isdigit(str[j])) {
                exponent = exponent * 10 + (str[j] - '0');

                if (exponent > 308) // beyond double safe range
                    return -999999.99;

                j++;
            }

            exponent *= expSign;

            value = value * pow(10, exponent);

            if (isinf(value) || fabs(value) > numeric_limits<double>::max())
                return -999999.99;
        }

        // --- Step 5: ensure no invalid continuation ---
        if (j < n) {
            // If next char continues a malformed number → reject
            if (str[j] == '.' || str[j] == 'e' || str[j] == 'E' ||
                str[j] == '+' || str[j] == '-' || isdigit(str[j])) {
                return -999999.99;
            }
        }

        return sign * value;
    }

    return -999999.99;
}

int main() {
    string input;

    while (true) {
        cout << "Enter a string (or 'END' to quit): ";
        getline(cin, input);

        if (input == "END") {
            cout << "Program terminated." << endl;
            break;
        }

        double result = extractNumeric(input);

        if (result == -999999.99) {
            cout << "Invalid input: no valid floating-point number found\n";
        } else {
            //cout << fixed << setprecision(4);
            cout << "Extracted number: " << result << endl;
        }
    }

    return 0;
}

