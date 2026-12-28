#include "storage/FileStorage.hpp"
#include <fstream>
#include <iostream>
#include <utility>

using namespace std;

FileStorage::FileStorage(string filePath) : filePath(move(filePath)) {}

bool FileStorage::save(const string &data)
{
    ofstream outFile(filePath);
    if (!outFile.is_open())
    {
        cerr << "Error opening file for writing: " << filePath << endl;
        return false;
    }
    outFile << data;
    outFile.close();
    cout << "[FileStorage] Document successfully saved to " << filePath << "\n";
    return true;
}