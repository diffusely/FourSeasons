#include "Core/Application.h"

int main()
{
    Application App;
    if (!Application::Init(App))
        return -1;

    Application::Run(App);
    return 0;
}