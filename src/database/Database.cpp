#include "Database.h"
#include <iostream>

Database::Database() {
    db = nullptr;
}

Database::~Database() {
    if (db != nullptr) {
        sqlite3_close(db);
    }
}

bool Database::connect(const std::string& filename) {
    int result = sqlite3_open(filename.c_str(), &db);

    if (result != SQLITE_OK) {
        std::cout << "Database connection failed: "
                  << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    std::cout << "Database connected successfully!" << std::endl;
    return true;
}

bool Database::createTables() {
    const char* sql =
        "CREATE TABLE IF NOT EXISTS events ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "title TEXT NOT NULL,"
        "description TEXT,"
        "date TEXT NOT NULL,"
        "venue TEXT NOT NULL"
        ");";

    char* errorMessage = nullptr;

    int result = sqlite3_exec(
        db, sql, nullptr, nullptr, &errorMessage
    );

    if (result != SQLITE_OK) {
        std::cout << "Table creation failed: "
                  << errorMessage << std::endl;

        sqlite3_free(errorMessage);
        return false;
    }

    std::cout << "Events table created successfully!" << std::endl;
    return true;
}

bool Database::addEvent(const Event& event) {
    const char* sql =
        "INSERT INTO events (title, description, date, venue) "
        "VALUES (?, ?, ?, ?);";

    sqlite3_stmt* statement = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &statement, nullptr)
        != SQLITE_OK) {
        std::cout << "Failed to prepare SQL statement." << std::endl;
        return false;
    }

    sqlite3_bind_text(statement, 1, event.title.c_str(), -1,
                      SQLITE_TRANSIENT);

    sqlite3_bind_text(statement, 2, event.description.c_str(), -1,
                      SQLITE_TRANSIENT);

    sqlite3_bind_text(statement, 3, event.date.c_str(), -1,
                      SQLITE_TRANSIENT);

    sqlite3_bind_text(statement, 4, event.venue.c_str(), -1,
                      SQLITE_TRANSIENT);

    int result = sqlite3_step(statement);

    sqlite3_finalize(statement);

    if (result != SQLITE_DONE) {
        std::cout << "Failed to insert event." << std::endl;
        return false;
    }

    return true;
}

std::vector<Event> Database::getAllEvents() {
    std::vector<Event> events;

    const char* sql =
        "SELECT id, title, description, date, venue FROM events;";

    sqlite3_stmt* statement = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &statement, nullptr)
        != SQLITE_OK) {
        std::cout << "Failed to retrieve events." << std::endl;
        return events;
    }

    while (sqlite3_step(statement) == SQLITE_ROW) {
        Event event;

        event.id = sqlite3_column_int(statement, 0);

        event.title = reinterpret_cast<const char*>(
            sqlite3_column_text(statement, 1));

        event.description = reinterpret_cast<const char*>(
            sqlite3_column_text(statement, 2));

        event.date = reinterpret_cast<const char*>(
            sqlite3_column_text(statement, 3));

        event.venue = reinterpret_cast<const char*>(
            sqlite3_column_text(statement, 4));

        events.push_back(event);
    }

    sqlite3_finalize(statement);

    return events;
}