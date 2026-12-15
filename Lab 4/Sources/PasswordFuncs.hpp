#pragma once

#include <iostream>
#include <windows.h>
#include <bcrypt.h>
#include <iomanip>
#include <sstream>
#include <random>
#include <fstream>
#include <vector>

using namespace std;

namespace pwUtils {
    class hashFuncs {
        public:
            static string generateHash(const string& input);
            static string generateSalt();

            /// @brief hashes given string using randomly generated salt
            /// @param input any string
            /// @return salt:hash
            static string hashString_s(const string& input, const string& fixedSalt = "");

            /// @brief checks if given string matches saltedHash
            /// @param base string you want to check
            /// @param saltedHash salt:hash pair you want to check against
            /// @return 1 if base matches saltedHash, 0 on no match, -1 on error
            static int verifyString_s(const string& base, const string& saltedHash, const string& fixedSalt = "");
    };

    class csvFuncs {
        private:
            fstream _fstream;
            string _fileName;

        public:
            csvFuncs(string filename);

            ~csvFuncs();

            vector<string> getFirstValuesByKey(string key, int key_column);

            int getFirstRowByKey(string key, int keyColumn);

            int writeValuesToFile(vector<string> what);

            int removeRowFromFile(int stringIndex);

            int replaceValuesByKey(string key, int keyColumn, vector<string> newValues);

            bool validateStringByChar(const string &stringToValidate, const string& validateAgainst);

            //bool validateStringByRegEx(string &stringToValidate, RegEx);
    };

}