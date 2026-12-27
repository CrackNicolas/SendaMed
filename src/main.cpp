#include <windows.h>
#include <string>
#include "ui/menus.h"
#include "ui/ui.h"

int main() {
	// Los .dat se buscan junto al ejecutable, se abra como se abra
	char ruta[MAX_PATH];
	DWORD largo = GetModuleFileNameA(NULL, ruta, MAX_PATH);
	if (largo > 0 && largo < MAX_PATH) {
		std::string carpeta(ruta, largo);
		SetCurrentDirectoryA(carpeta.substr(0, carpeta.find_last_of("\\/")).c_str());
	}
	Iniciar_consola();
	Menu_principal();
	Restaurar_consola();
	return 0;
}