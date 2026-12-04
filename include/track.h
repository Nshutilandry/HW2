#ifndef TRACK_H
#define TRACK_H

#include <string>
#include "duration.h"

// A track pairs a title with its duration.
struct Track {
    std::string title;
    Duration length;
};

#endif