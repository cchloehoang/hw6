#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>

typedef std::size_t HASH_INDEX_T;

struct MyStringHash {
    HASH_INDEX_T rValues[5] { 983132572, 1468777056, 552714139, 984953261, 261934300 };
    MyStringHash(bool debug = true)
    {
        if(false == debug){
            generateRValues();
        }
    }
    // hash function entry point (i.e. this is h(k))
    HASH_INDEX_T operator()(const std::string& k) const
    {
        // Add your code here
      HASH_INDEX_T w[5] = {0, 0, 0, 0, 0};
      int box = 4;
      int end = (int)k.size();
      while (end > 0) {
        int start = end - 6;
        if (start < 0) {
          start = 0;
        }
      HASH_INDEX_T total = 0;
      for (int j = start; j < end; j++) {
        total = total * 36 + letterDigitToNumber(k[j]);
      }
      w[box] = total;

      end = start;
      box--;

      }

      HASH_INDEX_T answer = 0;
      for (int n = 0; n < 5; n++) {
        answer = answer +rValues[n] * w[n];
      }

      return answer;

      }

      

    // A likely helper function is to convert a-z,0-9 to an integral value 0-35
    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
        // Add code here or delete this helper function if you do not want it
      if (letter >= 'A' && letter <= 'Z') {
        return letter - 'A';
      }
      if (letter >= 'a' && letter <= 'z') {
        return letter - 'a';
      }
      return letter - '0' + 26;
    }

    // Code to generate the random R values
    void generateRValues()
    {
        // obtain a seed from the system clock:
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 generator (seed);  // mt19937 is a standard random number generator

        // Simply call generator() [it has an operator()] to get another random number
        for(int i{ 0 }; i < 5; ++i)
        {
            rValues[i] = generator();
        }
    }
};

#endif
