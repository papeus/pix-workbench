#include <Arduino.h>

#include "pix/core/Application.hpp"

namespace
{
pix::core::Application application;
}

void setup()
{
    application.begin();
}

void loop()
{
    application.update();
}