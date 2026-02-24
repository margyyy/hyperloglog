#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <cstdint>
#include <bitset>
#include <algorithm>
#include <cstring>
#include <bits/stdc++.h>
#include <cmath>
#include <fstream>

uint64_t hash64(const std::string &value)
{
    uint64_t hash = 0xcbf29ce484222325;
    for (char c : value)
    {
        hash ^= static_cast<uint64_t>(c);
        hash *= 0x100000001b3;
    }
    return hash;
}
struct bucket
{
    std::map<std::string, int> bucket;
};

std::string Extract_Bucket_ID(std::bitset<64> key)
{
    std::bitset<14> Bucket_ID;
    int count = 0;

    for (int i = 63; i >= 49; i--)
    {
        Bucket_ID[count] = key[i];
        count++;
    }

    std::string ID = Bucket_ID.to_string();
    std::reverse(ID.begin(), ID.end());
    return ID;
}

std::bitset<64> Take_Bits(uint64_t n)
{
    std::bitset<64> bits(n);
    return bits;
}

std::string Take_Struct(std::bitset<64> key)
{

    std::string temp = key.to_string();
    std::string STRUCT;

    for (int i = 14; i < 64; i++)
    {
        STRUCT.push_back(temp[i]);
    }

    return STRUCT;
}

int Take_RHO(std::string &STRUCT)
{
    int RHO = 0;
    for (char c : STRUCT)
    {
        if (c == '0')
        {
            RHO++;
        }
        else
        {
            break;
        }
    }
    return RHO + 1;
}

void Insert_MAP(struct bucket &place_in_bucket, std::string ID, int RHO)
{
    if (place_in_bucket.bucket.find(ID) != place_in_bucket.bucket.end())
    {
        if (place_in_bucket.bucket[ID] < RHO)
        {
            place_in_bucket.bucket[ID] = RHO;
            std::cout << "RHO updated in " << ID << std::endl;
        }
    }
    else
    {
        place_in_bucket.bucket.insert(std::pair<std::string, int>(ID, RHO));
        std::cout << "RHO " << RHO << " insert in " << ID << std::endl;
    }
}

double HyperLogLogCalc(struct bucket &place_in_bucket)
{
    double size = place_in_bucket.bucket.size();
    double alpha = 0.7213 / (1 + 1.079 / size);

    double sum = 0.0;

    for (const auto &ID : place_in_bucket.bucket)
    {
        int rho = ID.second;
        sum += std::pow(2, -rho);
    }

    double calc = alpha * size * size / sum;
    return calc;
}

int main()
{

    bucket place_in_bucket;

    // READ FILE
    std::string value;
    std::ifstream ReadFrom("data.txt");

    if (!ReadFrom)
    {
        std::cerr << "Error to read the file!" << std::endl;
        return 1;
    }

    long countSET = 0.0;
    long fiveth;
    long onemilion;
    long fivemilion;
    while (std::getline(ReadFrom, value))
    {
        // hash and bit
        uint64_t Hashed_Value = hash64(value);
        std::bitset<64> Hashed_Value_Convert = Take_Bits(Hashed_Value);

        // extract ID and find RHO
        std::string Bucket_ID = Extract_Bucket_ID(Hashed_Value_Convert);

        std::string Bucked_STRUCT = Take_Struct(Hashed_Value_Convert);

        /* std::cout << Bucket_ID << " --> " << Bucked_STRUCT << std::endl; */

        int rho = Take_RHO(Bucked_STRUCT);

        // fill the bucket

        Insert_MAP(place_in_bucket, Bucket_ID, rho);
        
    }

    double estimate = HyperLogLogCalc(place_in_bucket);
    int mapsize = place_in_bucket.bucket.size();
    std::ofstream RESULT("result.txt");
    RESULT << estimate << " Unique words find!"<< "\n" << mapsize << " bucket created on 16384" << std::endl;

    return 0;
}