#pragma once

namespace pix::core
{

class Application
{
public:
    Application() = default;
    ~Application() = default;

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    void begin();
    void update();

private:
    void printSystemInformation();
};

} // namespace pix::core 