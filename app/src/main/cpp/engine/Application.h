#pragma once

namespace GameEngine {

class Application {
public:
    Application();
    ~Application();

    void initialize();
    void shutdown();

    int getWidth() const { return width; }
    int getHeight() const { return height; }

private:
    int width = 1024;
    int height = 576;
};

}
