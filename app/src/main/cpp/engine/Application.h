#pragma once

#include <string>

class Application {
public:
    Application();
    ~Application();

    void initialize();
    void shutdown();
    void setWindowSize(int width, int height);
    int width() const;
    int height() const;
    float aspectRatio() const;

private:
    int width_ = 1280;
    int height_ = 720;
};
