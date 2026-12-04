#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>
#include <string>
#include <vector>
#include "Event.h"

class Database {
private:
    sqlite3* db;

public:
    Database();
    ~Database();

    bool connect(const std::string& filename);
    bool createTables();

    bool addEvent(const Event& event);
    std::vector<Event> getAllEvents();
};

#endif