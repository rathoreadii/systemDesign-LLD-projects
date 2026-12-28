#include "storage/DBStorage.hpp"
#include <iostream>
#include <utility>

using namespace std;

DBStorage::DBStorage(string connectionString) : connectionString(move(connectionString)) {}

bool DBStorage::save(const string &data)
{
    // Simulate saving data to a database using the connection string
    cout << "[DBStorage] Saving document to database with connection: " << connectionString << "\n";
    cout << "[DBStorage] Data: " << data.size() << " characters\n";
    // Here you would implement actual database saving logic
    return true; // Return true to indicate success
}