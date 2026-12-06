#include <Windows.h>
#include "StartForm.h"

using namespace Project19;

/*
void EnableConsole()
{
    AllocConsole();
    freopen("CONOUT$", "w", stdout);  // Redirect stdout to console
    freopen("CONOUT$", "w", stderr);  // Redirect stderr to console
    cout << "Console is now attached!" << endl;
}
*/

[STAThread]
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    //EnableConsole();
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    Application::Run(gcnew StartForm);

    return 0;
}