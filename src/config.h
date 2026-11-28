#pragma once
#include <unordered_map>
#include <string>

namespace config
{

/*
 * Comment out the below macro if you don't want the server
 * to re-use addresses.
 */
#define reuse_address

/*
 * The TCP port that the server will use:
 */
inline int port = 8080;

/*
 * Use the below to declare what files are to be accessable:
 * { HTTP URL path, fs path relative to project root }
 */
inline std::unordered_map<std::string, std::string> route_targets = {
    { "/", "assets/index.html" },
    { "/index", "assets/index.html" },
};

};
