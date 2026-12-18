class DynamicArray {
public:

    int *arr;
    int size = 0;
    int capacity = 0;

    DynamicArray(int capacity) {
        arr = new int[capacity];
        this->capacity = capacity;
    }

    int get(int i) {
        return arr[i];
    }

    void set(int i, int n) {
        arr[i] = n;
    }

    void pushback(int n) {
        if(size == capacity)
        resize();

        arr[size++] = n;
    }

    int popback() {
        if(size > 0)
        {
            int temp = arr[size-1];
            size--;
            return temp;
        }
        return -1;
    }

    void resize() {
        int *temp = new int[2*capacity];

        for(int i = 0; i < capacity; i++)
        temp[i] = arr[i];

        delete[] arr;

        arr = temp;

        capacity *= 2;
    }

    int getSize() {
        return size;
    }

    int getCapacity() {
        return capacity;
    }
};
