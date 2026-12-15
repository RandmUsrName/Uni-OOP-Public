#include "passwordFuncs.hpp"

using namespace std;

namespace pwUtils {
    string hashFuncs::generateHash(const string& input) {
        BCRYPT_ALG_HANDLE bHandle = NULL;
        stringstream strStream;
        DWORD hashLen = 32;
        BYTE hash[32];

        BCryptOpenAlgorithmProvider(&bHandle, BCRYPT_SHA256_ALGORITHM, NULL, 0);

        BCryptHash(bHandle, NULL, 0, (PBYTE)input.c_str(), input.length(), hash, hashLen);

        BCryptCloseAlgorithmProvider(bHandle, 0);

        for (int i = 0; i < 32; i++) {
            strStream << hex << setw(2) << setfill('0') << (int)hash[i];
        }
        return strStream.str();
    }

    string hashFuncs::generateSalt() {
        vector<BYTE> salt(16);
        stringstream strStream;

        BCryptGenRandom(NULL, salt.data(), salt.size(), BCRYPT_USE_SYSTEM_PREFERRED_RNG);
        
        for (BYTE b : salt) {
            strStream << hex << setw(2) << setfill('0') << (int)b;
        }
        return strStream.str();
    }

    string hashFuncs::hashString_s(const string& input, const string& fixedSalt) {
        string salt = generateSalt();
        string saltedInput = input + salt + fixedSalt;
        string hash = generateHash(saltedInput);
        
        return salt + ":" + hash;
    }

    int hashFuncs::verifyString_s(const string& base, const string& saltedHash, const string& fixedSalt) {
        size_t sepPos = saltedHash.find(':');
        if (sepPos == saltedHash.npos) return -1;
        
        string salt = saltedHash.substr(0, sepPos);
        string hash = saltedHash.substr(sepPos + 1);
        
        string saltedbase = base + salt + fixedSalt;
        string newHash = generateHash(saltedbase);
        //cout << salt << " | " << hash << " | " << base << endl;
        //cout << newHash << endl;

        if (newHash == hash) {return 1;}
        return 0;
    }

    csvFuncs::csvFuncs(string filename) {
        _fstream.open(filename + ".csv", ios::in | ios::out | ios::app);
        _fileName = filename;

        if (!_fstream.is_open()) {
            cerr << "csvFuncs: Failed to open fstream\n";
        }
    }
    
    csvFuncs::~csvFuncs() {
        _fstream.close();

        if (_fstream.is_open()) {
            cerr << "csvFuncs: Failed to close fstream\n";
        } 
    }

    vector<string> csvFuncs::getFirstValuesByKey(string key, int key_column) {
        string line;
        vector<string> values;
        _fstream.clear();
        _fstream.seekg(0, ios::beg);

        while (getline(_fstream, line)) {
            values.clear();
            size_t searchpos = 0;
            int sepCount = 0;

            while (true) {
                size_t sepPos = line.find(',', searchpos);
                if (sepPos == string::npos) {
                    string substr = line.substr(searchpos);
                    values.push_back(substr);
                    break;
                }
                string substr = line.substr(searchpos, sepPos - searchpos);
                values.push_back(substr);
                searchpos = sepPos + 1;
                sepCount++;
            }

            if (values.size() <= key_column) {
                continue;
            }

            if (values[key_column] == key) {
                return values;
            }
        }

        return vector<string>();
    }

    int csvFuncs::getFirstRowByKey(string key, int key_column) {
        string line;
        vector<string> values;
        
        _fstream.clear();
        _fstream.seekg(0, ios::beg);

        int iteration = 0;
        while (getline(_fstream, line)) {
            values.clear();
            size_t searchpos = 0;
            int sepCount = 0;

            while (true) {
                size_t sepPos = line.find(',', searchpos);
                if (sepPos == string::npos) {
                    string substr = line.substr(searchpos);
                    values.push_back(substr);
                    break;
                }
                string substr = line.substr(searchpos, sepPos - searchpos);
                values.push_back(substr);
                searchpos = sepPos + 1;
                sepCount++;
            }

            if (values.size() <= key_column) {
                continue;
            }

            if (values[key_column] == key) {
                return iteration;
            }
            
            iteration ++;
        }

        return -1;        
    }

    int csvFuncs::writeValuesToFile(vector<string> what) {
        _fstream.clear();
        _fstream.seekp(0, ios::end);
        
        if (_fstream.tellp() > 0) {_fstream << "\n";}
        
        for (size_t i = 0; i < what.size(); ++i) {
            _fstream << what[i];
            if (i < what.size() - 1) {_fstream << ",";}
        }
        
        _fstream.flush();
        return 0;
    }

    int csvFuncs::removeRowFromFile(int stringIndex) {
        vector<string> allRows;
        string line;
        
        _fstream.clear();
        _fstream.seekg(0, ios::beg);
        
        int currentIndex = 0;
        while (getline(_fstream, line)) {
            if (line.empty()) continue;
            
            if (currentIndex != stringIndex) {
                allRows.push_back(line);
            }
            
            currentIndex++;
        }
        
        if (stringIndex >= currentIndex || stringIndex < 0) {
            cerr << "csvFuncs: Invalid index " << stringIndex << ", max index: " << currentIndex - 1 << "\n";
            return -2;
        }
        
        _fstream.close();
        _fstream.open(_fileName + ".csv", ios::out | ios::trunc);
        
        if (!_fstream.is_open()) {
            cerr << "csvFuncs: Failed to reopen file for writing\n";
            return -3;
        }
        
        for (int i = 0; i < allRows.size(); i++) {
            _fstream << allRows[i] << (i < allRows.size()-1 ? "\n" : "");
        }
        
        _fstream.flush();
        
        _fstream.close();
        _fstream.open(_fileName + ".csv", ios::in | ios::out | ios::app);
        
        return 0;
    }

    int csvFuncs::replaceValuesByKey(string Key, int keyColumn, vector<string> newValues) {
        vector<string> allRows;
        string line;
        int rowToReplace = getFirstRowByKey(Key, keyColumn);
        
        _fstream.clear();
        _fstream.seekg(0, ios::beg);
        
        int currentIndex = 0;
        while (getline(_fstream, line)) {
            if (line.empty()) continue;
            
            if (currentIndex != rowToReplace) {
                allRows.push_back(line);
            }
            else {
                string newValuesString;
                int counter = 0;
                for (string str : newValues) {
                    newValuesString += str;
                    if (counter + 1 < newValues.size()) {newValuesString += ",";}
                    counter++;
                }
                allRows.push_back(newValuesString);
            }
            
            currentIndex++;
        }
        
        if (rowToReplace >= currentIndex || rowToReplace < 0) {
            cerr << "csvFuncs: Invalid index " << rowToReplace << ", max index: " << currentIndex - 1 << "\n";
            return -2;
        }
        
        _fstream.close();
        _fstream.open(_fileName + ".csv", ios::out | ios::trunc);
        
        if (!_fstream.is_open()) {
            cerr << "csvFuncs: Failed to reopen file for writing\n";
            return -3;
        }
        
        for (int i = 0; i < allRows.size(); i++) {
            _fstream << allRows[i] << (i < allRows.size()-1 ? "\n" : "");
        }
        
        _fstream.flush();
        
        _fstream.close();
        _fstream.open(_fileName + ".csv", ios::in | ios::out | ios::app);
        
        return 0;
    }

    bool csvFuncs::validateStringByChar(const string& stringToValidate, const string& validateAgainst) {
        for (char character : stringToValidate) {
            if (validateAgainst.find(character) == validateAgainst.npos) {
                return false;
            }
        }

        return true;
    }

}