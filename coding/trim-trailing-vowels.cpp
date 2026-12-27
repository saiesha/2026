class Solution {
public:
    string trimTrailingVowels(string s) {
        int pos = s.length()-1;
        for(; pos >= 0;)
        {
            if((s[pos] !='a') && (s[pos] != 'e') && (s[pos] !='i') && (s[pos] != 'o') && (s[pos] != 'u'))
            {
                break;
            }
            else pos--;
        }

        s.erase(pos+1, s.length()-pos);
        return s;
    }
};
