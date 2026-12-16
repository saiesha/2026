// Online C++ Compiler - Build, Compile and Run your C++ programs online in your favorite browser
/*
You approach a group of Elves searching for the contraptions, gizmos, and apparatuses. They have had no luck searching through the hundreds of crates, but one of the Elves seems to recall that they used to have a lot of apparatuses and gizmos and contraptions.

Maybe there's a faster way to find what they're looking for: identify the three most common IDs in the list. For example:

57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76
In this list, the three most common IDs are 76, 57, and 43. Surely, these are the IDs for the gizmos, contraptions, and apparatuses! (Multiplying these IDs together gives 186276.)

Analyze your list of IDs. What do you get if you multiply together the three IDs which appear most often?
*/
#include<iostream>
#include<fstream>
#include<vector>
#include<unordered_map>
using namespace std;

int main()
{
    //This problem requires calculation of frequency, sorting according to frequency - either heap or buckets can be used.
    //Here the total number of values required is 3.
  
    ifstream file("input.txt");
    vector<vector<int>> buckets;
    int num;
    unordered_map<int, int> mp;    

    // Read from the file and store it inside the hash map.
    while(file >> num)
    {
        mp[num]++; // Frequency counting
    }

    // Close the file as the reading is completed.
    file.close();

    //Resize the buckets' size inorder to not underutilise the space/ cause need for repeated resizing in the future
    buckets.resize(mp.size()+1);

    // Push the numbers into the buckets according to the frequency.
    // 1 frequency will be in bucket 1, elements with frequency 2 in bucket 2 etc.
    // Push the keys as elements into the array. The values/frequency are the indices.
    for(auto it: mp)
    {
        buckets[it.second].push_back(it.first);
    }

    // We need only three max values
    // To calculate product of it - have a variable
    int k = 3;
    int prod = 1;

    // From maximum frequency to minimum frequency, traverse the buckets
    for(int i = buckets.size()-1; i >= 0; i--)
    {
       // Each bucket may have multiple numbers so use -> auto number: vector[frequency]
       for(auto el: buckets[i])
       {
           if(k==0)
           break;

           // Calculate the product and decrement k i.e 3, 2, 1, 0 (Stops)
           prod*=el;
           k--;
       }
    }

    // Print the answer
    cout<<prod;
    
    return 0;
}
