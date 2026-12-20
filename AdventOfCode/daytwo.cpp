/*
From a brief conversation, you learn that the robot's job is to follow a long series of colorful waypoints, automatically watering, fertilizing, and weeding as it travels. The Elves are trying to figure out how far the robot's current program will take it.

The waypoints appear in a repeating pattern of six colors: red (r), orange (o), yellow (y), green (g), blue (b), and violet (v). The robot starts at a red waypoint. So, the first few waypoints look like this:

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv...
The robot has a program (your puzzle input) which tells it which color of waypoint to go to next. The robot always goes to the very next waypoint of the indicated color. So, if the robot were at a red waypoint, an instruction of o would cause it to travel a distance of 1 (to the waypoint directly in front of it), while an instruction of r would cause it to travel a distance of 6 before it found the next red waypoint.

For example, using ^ to mark the robot's current position, suppose the robot had a program of obbvb:

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
^ initial robot position

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
 ^ robot travels distance 1 to next orange waypoint

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
    ^ robot travels distance 3 to next blue waypoint

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
          ^ robot travels distance 6 to next blue waypoint

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
           ^ robot travels distance 1 to next violet waypoint

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
                ^ robot travels distance 5 to next blue waypoint
After these instructions, the robot has traveled a total distance of 16.

Here are a few more examples:

A robot with program roygbv would travel a total distance of 11.
A robot with program vbgyor would travel a total distance of 30.
A robot with program vvvvvv would travel a total distance of 35.
However, the robot's actual program is much longer. Starting at a red waypoint, what distance would the program cause the robot to travel?
*/

#include<fstream>
#include<iostream>
#include<string>
using namespace std;

int main()
{
    string inputs;
    ifstream file("input.txt");
    if(file)
    file >> inputs;
    file.close();
    cout<<inputs << endl;
    
    int prev = 1;
    int sum = 0;
    for(auto ch: inputs)
    {
        int curr = 0;
        switch(ch)
        {
            case 'r': {curr = 1;break;}
            case 'o': {curr = 2;break;}
            case 'y': {curr = 3;break;}
            case 'g': {curr = 4;break;}
            case 'b': {curr = 5;break;}
            case 'v': {curr = 6;break;}
        }
        // it follows something like:
        // |pc | r | o | y | g | b | v |
        // | r | 6 | 1 | 2 | 3 | 4 | 5 |
        // | o | 5 | 6 | 1 | 2 | 3 | 4 |
        // | y | 4 | 5 | 6 | 1 | 2 | 3 |
        // | g | 3 | 4 | 5 | 6 | 1 | 2 |
        // | b | 2 | 3 | 4 | 5 | 6 | 1 |
        // | v | 1 | 2 | 3 | 4 | 5 | 6 |
        // So if p == c -> 6 
        // And if c > p -> c-p
        // else its i.e c < p -> it is c-p mod 6 but mod for negative numbers is negative so, it is c-p + 6
        if(prev == curr)
        sum+=6;
        else
        {
            // Incase curr is less than prev i.e we have to traverse to the next loop, add 6
            sum += (curr-prev)+((curr<prev)?6:0);
        }
        
        prev = curr;
    }
    cout << sum;
    
    return 0;
}
