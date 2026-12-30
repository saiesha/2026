class Solution {
public:
    int calPoints(vector<string>& operations) {
        int score = 0;
        stack<int> st;

        for(auto op: operations)
        {
            if(op == "+")
            {
                int second = st.top();
                st.pop();
                int first = st.top();
                st.pop();

                st.push(first);
                st.push(second);
                st.push(first+second);
            }
            else if(op == "D")
            {
                int first = st.top();

                st.push(first*2);
            }
            else if(op == "C")
            {
                st.pop();
            }
            else
            {
                int sc = stoi(op);
                st.push(sc);
            }
        }

        while(!st.empty())
        {
            score += st.top();
            st.pop();
        }

        return score;
    }
};
