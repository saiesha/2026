/*
While they're loaded onto the train, you go to help the Elves looking for the remaining three types of things they need: thingamabobs, thingamajigs, and screws. One of the Elves vaguely recalls her grandfather complaining about how he had to walk all the way across the shed every time he needed a thingamajig, thingamabob, or a screw, since there were always so few containers of each.

This time, you'll need to identify the three least common IDs in the list. In the example list above, the three least common IDs are 45, 78, and 55; these multiply together to produce 193050.

Analyze your list of IDs again. What do you get if you multiply together the three IDs which appear least often?
Top K least frequent elements
*/
#include<iostream>
#include<vector>
#include<fstream>
#include<unordered_map>
using namespace std;

int main()
{
    // Read from file, (And also close the file once you are done)
    // include them in hashmap - frequency counting
    // Use vectors as buckets or use heap to get the numbers with minimum frequency
    // Calculate product and print it.
    
    ifstream file("input.txt");
    unordered_map<int, int> mp;
    int num;
    vector<vector<int>> buckets;
    
    while(file >> num)
    {
        mp[num]++;
    }
    
    file.close();
    
    // Resize the buckets vector accordingly
    buckets.resize(mp.size()+1);
    
    // Push the elements into the buckets according to the frequency (Frequency = index, keys = values/vector of integers)
    for(auto it: mp)
    { 
        // Use push_back and not = as its a vector of vectors, multiple elements in the same index are there.
        buckets[it.second].push_back(it.first);
    }
    
    int k = 3; // We need only the 3 minimum numbers.
    int prod = 1; // To calculate the product of the 3 minimum IDs.
    
    for(int i = 0; i < buckets.size(); i++)
    {
        for(auto el: buckets[i])
        {
            if(k==0)
            break;
            
            prod = prod*el;
            k--;
        }
    }
    
    cout << prod;
    
    
    return 0;
}
