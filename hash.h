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

        // need an unsigned long long for up to 5 groups of 6
        unsigned long long w[5] = {0, 0, 0, 0, 0};

        int len = k.length();

        for (int i = 4; i >= 0; i--) {
          //get the char for the beginning and the last position of this group
          int end = len - ((4-i)*6);
          int start = end - 6;

          if (end <= 0) { //all characters are processed
            break;
          }

          if (start < 0) { //reset start if we go past the end
            start = 0;
          }

          unsigned long long basePow = 1; // ^0 then multiply by 36 each time
          unsigned long long val = 0;

          for (int j = end -1; j >= start; j--) {
            unsigned long long digitVal = letterDigitToNumber(k[j]);
            val += digitVal * basePow;
            basePow *= 36;
          }
          w[i] = val;
        }

        unsigned long long hash = 0;
        for (int i = 0; i < 5; i++) {
          hash+= (unsigned long long)rValues[i] * w[i];
        }

        return hash;
    }

    // A likely helper function is to convert a-z,0-9 to an integral value 0-35
    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
        // Add code here or delete this helper function if you do not want it
      // convert upper to lowercase
      // map each letter to a val between 0-25
      // map each digit to a val between 26-35

      if(letter >= 'A' && letter <= 'Z') {
        letter = letter - 'A' + 'a';
      }

      if(letter >= 'a' && letter <= 'z') {
        return (letter - 'a');
      }

      if(letter >= '0' && letter <= '9') {
        return (letter - '0' + 26);
      }

      return 0; // as long as input valid it won't reach here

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
