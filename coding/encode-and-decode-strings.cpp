class Codec {
public:

    // Encodes a list of strings to a single string.
    string encode(vector<string>& strs) {
        string encoded;

        for(auto str: strs)
        encoded += str+"##encoded##";
        return encoded;
    }

    // Decodes a single string to a list of strings.
    vector<string> decode(string s) {
        vector<string> decoded;
        string delimeter = "##encoded##";
        int pos = 0;

        while(s.size()>0)
        {
            pos = s.find("##encoded##");
            string temp = s.substr(0, pos);
            s.erase(0, pos+11);
            decoded.push_back(temp);
        }

        return decoded;
    }
};

// Your Codec object will be instantiated and called as such:
// Codec codec;
// codec.decode(codec.encode(strs));
