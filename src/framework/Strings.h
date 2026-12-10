//
// Created by Alessandro Mascolo on 19/08/24.
//

#ifndef PS2APP_STRINGS_H
#define PS2APP_STRINGS_H

#include <string>
#include <vector>

/// Various useful functions for manipulating strings
namespace Strings {
std::string Join(std::vector<std::string> elements,
                 const std::string& delimiter);
}

#endif // PS2APP_STRINGS_H
