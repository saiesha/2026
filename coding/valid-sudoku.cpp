class Solution {
public:
    bool isValidSudoku(vector<vector<char>>& board) {
        unordered_set<int> rows[9];
        unordered_set<int> cols[9];
        unordered_set<int> boxes[9];

        for(int i = 0; i < 9; i++)
        {
            for(int j = 0; j < 9; j++)
            {
                if(board[i][j] == '.')
                continue;
                
                if(rows[i].find(board[i][j]) != rows[i].end())
                return false;
                rows[i].insert(board[i][j]);

                if(cols[j].find(board[i][j]) != cols[j].end())
                return false;
                cols[j].insert(board[i][j]);

                int boxnum = 3*(i/3)+(j/3);

                if(boxes[boxnum].find(board[i][j]) != boxes[boxnum].end())
                return false;
                boxes[boxnum].insert(board[i][j]);
            }
        }

        return true;
    }
};
