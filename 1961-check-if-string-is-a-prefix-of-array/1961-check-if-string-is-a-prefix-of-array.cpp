class Solution {
public:
    bool isPrefixString(string s, vector<string>& w) {
        string a = "";
        for (int i = 0; i<w.size(); i++) {
            a.append(w[i]);
            if (a == s) {
                return true;
            }
            if (a.size() > s.size()) {
                return false;
            }
        }
        return false;
    }
};