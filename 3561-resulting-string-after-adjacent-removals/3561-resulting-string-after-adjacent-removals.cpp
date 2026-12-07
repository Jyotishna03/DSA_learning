#include <cmath>
#include <string>

using namespace std;

class Solution {
public:
    string resultingString(string s) {
        string st;
        st.reserve(s.size());

        for (char c : s) {
            if (!st.empty()) {
                int diff = abs(static_cast<int>(st.back()) - static_cast<int>(c));
                if (diff == 1 || diff == 25) {
                    st.pop_back();
                    continue;
                }
            }
            st.push_back(c);
        }

        return st;
    }
};