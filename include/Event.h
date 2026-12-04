#ifndef EVENT_H
#define EVENT_H

#include <string>

struct Event {
    int id;
    std::string title;
    std::string description;
    std::string date;
    std::string venue;
};

#endif