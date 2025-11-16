// Author Name : Sreeman Reddy Madireddy

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

class hamming {

public:
    string data;       // raw data received
    int m, r = 0;      // m = length of raw data, r = redundant bits count
    char* msg;         // stores total bits (data + redundant)

    hamming(string data) {

        this->data = data;

        // Reverse the received data
        reverse(data.begin(), data.end());

        m = data.size();
        int power = 1;

        // Calculate number of redundant bits
        while (power < (m + r + 1)) {
            r++;
            power *= 2;
        }

        // Allocate memory dynamically (1-indexed)
        msg = new char[m + r + 1];

        int curr = 0;

        // Fill message array with data bits & placeholders for redundant bits
        for (int i = 1; i <= m + r; i++) {
            if (i & (i - 1)) {
                msg[i] = data[curr++];
            } else {
                msg[i] = 'n';
            }
        }

        setRedundantBits();
    }

    // Display final message (data + redundant bits)
    void showmsg() {
        cout << "The data packet to be sent is: ";
        for (int i = m + r; i >= 1; i--) {
            cout << msg[i] << " ";
        }
        cout << endl;
    }

    // Set redundant bits
    void setRedundantBits() {
        int bit = 0;

        for (int i = 1; i <= m + r; i *= 2) {

            int count = 0;

            for (int j = i + 1; j <= m + r; j++) {
                if (j & (1 << bit)) {
                    if (msg[j] == '1') count++;
                }
            }

            msg[i] = (count & 1) ? '1' : '0';

            bit++;
        }

        showmsg();
    }

    // Receiver-side error detection
    void receiver() {

        string ans = "";
        int bit = 0;

        for (int i = 1; i <= m + r; i *= 2) {
            int count = 0;

            for (int j = i + 1; j <= m + r; j++) {
                if (j & (1 << bit)) {
                    if (msg[j] == '1') count++;
                }
            }

            if (count & 1) {
                ans.push_back(msg[i] == '1' ? '0' : '1');
            } else {
                ans.push_back(msg[i] == '0' ? '0' : '1');
            }

            bit++;
        }

        if (ans.find('1') != string::npos) {

            int power = 1, wrongbit = 0;

            for (int i = 0; i < ans.size(); i++) {
                if (ans[i] == '1') wrongbit += power;
                power *= 2;
            }

            cout << "Error detected at bit position: " << wrongbit << endl;
        } else {
            cout << "Correct data packet received." << endl;
        }
    }
};

int main() {

    string data = "1011001";

    hamming h(data);

    // To introduce an error manually, uncomment and modify this line:
    // h.msg[3] = (h.msg[3] == '0') ? '1' : '0';

    h.receiver();

    return 0;
}
