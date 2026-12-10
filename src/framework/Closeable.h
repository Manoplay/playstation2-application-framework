//
// Created by Alessandro Mascolo on 19/08/24.
//

#ifndef PS2APP_CLOSEABLE_H
#define PS2APP_CLOSEABLE_H

class Closeable {
public:
    virtual ~Closeable() = default;

    virtual void Close() = 0;
};

#endif //PS2APP_CLOSEABLE_H
