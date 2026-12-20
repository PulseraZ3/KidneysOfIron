#include "formMain.h"
#include "Principal_Menu.h"
using namespace System;
using namespace System::Windows::Forms;
[STAThread]
void main() {
	//Application::Run(gcnew warstrategy::formMain());
	Application::Run(gcnew warstrategy::Principal_Menu());
}