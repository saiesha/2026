class LLNode {
    public:
    int val;
    LLNode* next;

    LLNode(int value)
    {
        val = value;
        next = nullptr;
    }

    LLNode(int value, LLNode* next)
    {
        val = value;
        this->next = next;
    }
};

class LinkedList {
private:
    LLNode* head;
    LLNode* tail;
public:
    LinkedList() {
        head = new LLNode(-1);
        tail = head;
    }

    int get(int index) {
        int i = 0;
        LLNode* curr = head->next;

        while(curr != nullptr)
        {
            if(index == i)
            return curr->val;
            i++;
            curr = curr->next;
        }

        return -1;
    }

    void insertHead(int val) {
        LLNode* newNode = new LLNode(val);
        newNode->next = head->next;
        head->next = newNode;

        if(newNode->next == nullptr)
        tail = newNode;
    }
    
    void insertTail(int val) {
        tail->next = new LLNode(val);
        tail = tail->next;
    }

    bool remove(int index) {
        int i = 0;
        LLNode* prev = head;

        while(i<index && prev != nullptr)
        {
            i++;
            prev = prev->next;
        }

        while(prev != nullptr && prev->next != nullptr)
        {
            if(prev->next == tail)
            {
                tail = prev;
            }

            LLNode* tobedeleted = prev->next;
            prev->next = prev->next->next;
            delete tobedeleted;
            return true;
        }

        return false;
    }

    vector<int> getValues() {
        vector<int> values;

        LLNode* curr = head->next;

        while(curr != nullptr)
        {
            values.push_back(curr->val);
            curr = curr->next;
        }

        return values;
    }
};
