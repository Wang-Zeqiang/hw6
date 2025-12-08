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
        unsigned long long w[5] = {0};
        size_t length = k.size();
        size_t remainder = length % 6;
        size_t segments = length / 6;
        for(size_t i = segments; i > 0; i--){
            unsigned long long mul = 1;
            for(size_t j = 0; j < 6; j++){
                w[4-(segments-i)] += letterDigitToNumber(k[remainder+i*6-j-1]) * mul;
                mul *= 36;
            }
        }

        unsigned long long mul = 1;
        for(size_t i = 0; i < remainder; i++){
            w[4-segments] += letterDigitToNumber(k[remainder-i-1]) * mul;
            mul *= 36;
        }

        unsigned long long sum = 0;
        for(int i = 0; i < 5; i++){
            sum += rValues[i]*w[i];
        }

        return sum;
    }

    // A likely helper function is to convert a-z,0-9 to an integral value 0-35
    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
        // Add code here or delete this helper function if you do not want it
        HASH_INDEX_T num = 36;

        if(letter >= 48 && letter <= 57){
            num = (letter - '0') + 26;
        }
        else if(letter >= 65 && letter <= 90){
            num = letter - 'A';
        }
        else if(letter >= 97 && letter <= 122){
            num = letter - 'a';
        }

        return num;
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
